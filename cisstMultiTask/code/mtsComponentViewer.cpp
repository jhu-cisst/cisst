// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides
// Created on: 2010-09-07
//
// Copyright (c) 2010-2026 Johns Hopkins University

#include <cisstCommon/cmnUnits.h>
#include <cisstMultiTask/mtsComponentViewer.h>
#include <cisstMultiTask/mtsInterfaceRequired.h>
#include <cisstMultiTask/mtsManagerComponentBase.h>
#include <cisstOSAbstraction/osaPipeExec.h>
#include <cisstOSAbstraction/osaSleep.h>

void mtsComponentViewer::WriteString(osaPipeExec & pipe, const std::string & s, double CMN_UNUSED(timeoutInSec))
{
    WaitingForResponse = true;
    pipe.Write(s, s.length());
}

mtsComponentViewer::mtsComponentViewer(const std::string & name) :
    mtsTaskFromSignal(name),
    UDrawPipeConnected(false),
    UDrawResponse(""),
    ConnectionStarted(false),
    WaitingForResponse(false)
{
    SetInitializationDelay(30.0);  // Allow up to 30 seconds for it to start
    mtsInterfaceRequired * required = EnableDynamicComponentManagement();
    if (required) {
        required->SetMailBoxAndArgumentQueuesSize(1024);
        ManagerComponentServices->AddComponentEventHandler(&mtsComponentViewer::AddComponentHandler, this);
        ManagerComponentServices->RemoveComponentEventHandler(&mtsComponentViewer::RemoveComponentHandler, this);
        ManagerComponentServices->ChangeStateEventHandler(&mtsComponentViewer::ChangeStateHandler, this);
        ManagerComponentServices->AddConnectionEventHandler(&mtsComponentViewer::AddConnectionHandler, this);
        ManagerComponentServices->RemoveConnectionEventHandler(&mtsComponentViewer::RemoveConnectionHandler, this);
    } else {
        cmnThrow(std::runtime_error("mtsComponentViewer constructor: failed to enable dynamic component composition"));
    }
}

mtsComponentViewer::~mtsComponentViewer()
{
    this->Cleanup();
}

void mtsComponentViewer::Startup(void)
{
}

void mtsComponentViewer::Run(void)
{
    ProcessQueuedCommands();
    ProcessQueuedEvents();
    if (!UDrawPipeConnected) {
       ConnectToUDrawGraph();
       if (UDrawPipeConnected) {
           this->Logger()->info("Run: Sending all info");
           SendAllInfo();
       }
    }
    if (UDrawPipeConnected)
        ProcessResponse();
}

void mtsComponentViewer::Cleanup(void)
{
    // TEMP: do this here because otherwise it doesn't work (maybe CleanupInternal
    // takes too long to change the state)
    ChangeState(mtsComponentState::FINISHED);
    if (UDrawPipeConnected) {
        if (!ReaderThreadFinished) {
            ReaderThreadFinished = true;
            this->Logger()->info("Waiting for reader thread to finish");
            ReaderThread.join();
        }
        UDrawPipe.Close();
        UDrawPipeConnected = false;
        this->Logger()->warn("Exited");
    }
}

//*************************************** Event Handlers ******************************************************

void mtsComponentViewer::AddComponentHandler(const mtsDescriptionComponent &componentInfo)
{
    if (UDrawPipeConnected) {
        {
            mtsComponentState componentState = ManagerComponentServices->ComponentGetState(componentInfo);
            std::string buffer = GetComponentInUDrawGraphFormat(componentInfo.ComponentName, componentState);
            this->Logger()->info("Sending {}", buffer);
            WriteString(UDrawPipe, buffer);
        }
    }
}

void mtsComponentViewer::RemoveComponentHandler(const mtsDescriptionComponent &componentInfo)
{
    if (UDrawPipeConnected) {
        std::string message("graph(update([delete_node(\"");
        message.append(componentInfo.ComponentName);
        message.append("\")], []))\n");
        this->Logger()->info("Sending {}", message);
        WriteString(UDrawPipe, message);
    }
}

void mtsComponentViewer::ChangeStateHandler(const mtsComponentStateChange &componentStateChange)
{
    if (UDrawPipeConnected) {
        std::string buffer("graph(change_attr([node(\"");
        buffer.append(componentStateChange.ComponentName);
        buffer.append("\", [");
        buffer.append(GetStateInUDrawGraphFormat(componentStateChange.NewState));
        buffer.append("])]))\n");
        this->Logger()->info("Sending {}", buffer);
        WriteString(UDrawPipe, buffer);
    }
}

void mtsComponentViewer::AddConnectionHandler(const mtsDescriptionConnection &connection)
{
    if (UDrawPipeConnected) {
        {
            if (connection.Server.InterfaceName != mtsManagerComponentBase::InterfaceNames::InterfaceInternalProvided) {
                std::string buffer = GetConnectionInUDrawGraphFormat(connection);
                this->Logger()->info("Sending {}", buffer);
                WriteString(UDrawPipe, buffer);
            }
        }
    }
}

// uDraw needs an unambiguous, quoted-string-safe edge name for its callbacks.
static std::string UDrawEdgeName(const mtsDescriptionConnection & connection)
{
    static constexpr char hex[] = "0123456789abcdef";
    std::string name;
    for (const auto * part : {&connection.Client.ComponentName, &connection.Client.InterfaceName,
                              &connection.Server.ComponentName, &connection.Server.InterfaceName}) {
        name += '_';
        for (unsigned char byte : *part) {
            name += hex[byte >> 4];
            name += hex[byte & 15];
        }
    }
    return name;
}

void mtsComponentViewer::RemoveConnectionHandler(const mtsDescriptionConnection &connection)
{
    if (UDrawPipeConnected) {
        std::string message("graph(update([],[delete_edge(\"");
        message.append(UDrawEdgeName(connection));
        message.append("\")]))\n");
        this->Logger()->info("Sending {}", message);
        WriteString(UDrawPipe, message);
    }
}

//********************************* Local (protected) methods ***********************************************

bool mtsComponentViewer::ConnectToUDrawGraph(void)
{
    // Try to connect to UDrawGraph
    std::vector<std::string> arguments;
    arguments.push_back("-pipe");
    UDrawPipeConnected = UDrawPipe.Open("uDrawGraph", arguments, "rw");
    // wait for initial OK
    if (UDrawPipeConnected) {
        WaitingForResponse = true;
        UDrawResponse = "";
        // Create reader thread.
        ReaderThread = std::thread([this](){ ReadFromUDrawGraph(); });

        // Wait for initial OK
        for (int i = 0; (i < 100) && (UDrawResponse == ""); i++) {
            using namespace std::chrono_literals;
            osaSleep(10ms);
        }

        ProcessResponse();
        if (WaitingForResponse) {
            this->Logger()->error("ConnectToUDrawGraph: Failed to receive response");
        }

        /// Now initialize the system
        WriteString(UDrawPipe, "window(title(\"CISST Component Viewer\"))\n");
        WriteString(UDrawPipe, "app_menu(create_menus([menu_entry(\"redraw\", \"Redraw graph\"), "
                                                      "blank, "
                                                      "menu_entry(\"connectStart\", \"Connect Start...\"), "
                                                      "menu_entry(\"connectFinish\", \"Connect Finish\"), "
                                                      "menu_entry(\"connectCancel\", \"Connect Cancel\")]))\n");
        // Activate menu items (context-sensitive)
        ActivateMenuItems();

        // Default node rules (nr) could be removed -- not currently used
        WriteString(UDrawPipe, "visual(new_rules([er(\"CONNECTION\", [m([menu_entry(\"disconnect\", \"Disconnect\")])]), "
                                                 "nr(\"USER\", [m([menu_entry(\"start\", \"Start\"), "
                                                                  "menu_entry(\"stop\", \"Stop\")])])]))\n");
        WriteString(UDrawPipe, "drag_and_drop(dragging_on)\n");
        // Following is an example of how to create a TCL/TK window; in this case, a window with a single button "Connect"
        // that returns the message "connectPressed".
        // WriteString(UDrawPipe, "tcl(eval(\"button .b -text Connect -command {uDrawGraph tcl_answer connectPressed} ; pack .b\"))\n"); 
        this->Logger()->info("Connected to UDraw(Graph)");
    }
    return UDrawPipeConnected;
}

void mtsComponentViewer::ActivateMenuItems(void)
{
    std::string buffer("app_menu(activate_menus([\"redraw\", ");
    if (ConnectionStarted) {
        buffer.append("\"connectFinish\", ");
        buffer.append("\"connectCancel\"");
    } else {
        buffer.append("\"connectStart\"");
    }

    buffer.append("]))\n");
    WriteString(UDrawPipe, buffer);
}

void mtsComponentViewer::ReadFromUDrawGraph()
{
    ReaderThreadFinished = false;
    while (!ReaderThreadFinished) {
        if (UDrawResponse == "") {
            // Edge callbacks include all four encoded endpoint names.
            UDrawResponse = UDrawPipe.ReadUntil(4096, '\n');
            // Wake up Component Viewer (mtsTaskFromSignal) to process response
            PostCommandQueuedMethod();
            // Wait until component viewer signals that it is ready for new data
            if (GetState() == mtsComponentState::ACTIVE)
                ReadyToRead.Wait(3.0);  // 3 second timeout
            else {
                this->Logger()->warn("ReadFromUDrawGraph: waiting for ComponentViewer to become active, current state = {}",
                                     GetState().HumanReadable());
                ReadyToRead.Wait();    // no timeout
            }
        }
        else {
            this->Logger()->warn("ReadFromUDrawGraph: not ready to read new responses");
            // Wake up Component Viewer just in case
            PostCommandQueuedMethod();
        }
    }
    return;
}

// This function does not handle embedded quotes (i.e., \")
void mtsComponentViewer::ParseArgs(const std::string &input, std::string &arg1, std::string &arg2)
{
    size_t pos = input.find("\"");
    if (pos == std::string::npos) return;
    size_t epos = input.find("\"", pos+1);    
    if (epos == std::string::npos) return;
    arg1 = input.substr(pos+1, epos-pos-1);
    pos = input.find("\"", epos+1);
    if (pos == std::string::npos) return;
    epos = input.find("\"", pos+1);    
    if (epos == std::string::npos) return;
    arg2 = input.substr(pos+1, epos-pos-1);
}

void mtsComponentViewer::ProcessResponse(void)
{
    if (UDrawResponse != "") {
        // Parse command and args (if present).
        std::string command;
        std::string args;
        size_t pos = UDrawResponse.find('(');
        if (pos != std::string::npos) {
            command = UDrawResponse.substr(0,pos);
            size_t epos = UDrawResponse.rfind(')');
            if (epos != std::string::npos)
                args = UDrawResponse.substr(pos+1, epos-pos-1);
        }
        else {
            pos = UDrawResponse.find_first_of("\r\n");
            if (pos != std::string::npos)
                command = UDrawResponse.substr(0,pos);
        }

        if (command == "ok")
            WaitingForResponse = false;
        else if (command == "communication_error") {
            WaitingForResponse = false;
            this->Logger()->warn("UDrawGraph error: {}", args);
        }
        else if (command == "quit") {
            this->Logger()->warn("Received quit command from UDrawGraph");
            ReaderThreadFinished = true;
            Kill();
            // mtsTaskFromSignal::Kill should wake up thread (no need to call PostCommandQueuedMethod)
        }
        else if (command == "menu_selection") {
            // Remove leading and trailing quotes
            args = args.substr(1, args.size()-2);
            if (args == "redraw") {
                this->Logger()->info("Redrawing graph");
                SendAllInfo();
            }
            else if (args == "connectStart") {
                ConnectionRequest.Init();
                ConnectionStarted = true;
                ActivateMenuItems();
                WriteString(UDrawPipe, "window(show_status(\"Starting connection: choose required and provided interfaces\"))\n");
                this->Logger()->info("Starting connection -- choose required and provided interfaces");
            }
            else if (args == "connectFinish") {
                WriteString(UDrawPipe, "window(show_status(\"\"))\n");
                this->Logger()->info("Attempting connection: {}", ConnectionRequest.HumanReadable());
                ManagerComponentServices->Connect(ConnectionRequest);
                ChangeComponentBorder(ConnectionRequest.Client.ComponentName, BORDER_SINGLE);
                ChangeComponentBorder(ConnectionRequest.Server.ComponentName, BORDER_SINGLE);
                ConnectionStarted = false;
                ConnectionRequest.Init();
                ActivateMenuItems();
            }
            else if (args == "connectCancel") {
                WriteString(UDrawPipe, "window(show_status(\"\"))\n");
                ConnectionStarted = false;
                ChangeComponentBorder(ConnectionRequest.Client.ComponentName, BORDER_SINGLE);
                ChangeComponentBorder(ConnectionRequest.Server.ComponentName, BORDER_SINGLE);
                ConnectionRequest.Init();
                ActivateMenuItems();
                this->Logger()->info("Canceling connection request");
            }
        }
        else if (command == "popup_selection_edge") {
            std::string arg1, arg2;
            ParseArgs(args, arg1, arg2);
            if (arg2 == "disconnect") {
                for (const auto & connection : ManagerComponentServices->GetListOfConnections()) {
                    if (UDrawEdgeName(connection) == arg1) {
                        ManagerComponentServices->Disconnect(connection);
                        break;
                    }
                }
            }
        }
        else if (command == "popup_selection_node") {
            std::string arg1, arg2;
            ParseArgs(args, arg1, arg2);
            std::string componentName = arg1;
            if (arg2 == "start") {
                this->Logger()->warn("Starting component {}", arg1);
                ManagerComponentServices->ComponentStart(componentName);
            }
            else if (arg2 == "stop") {
                this->Logger()->warn("Stopping component {}", arg1);
                ManagerComponentServices->ComponentStop(componentName);
            }
            else if (arg2.compare(0, 9, "Required:") == 0) {
                if (ConnectionStarted) {
                    ChangeComponentBorder(ConnectionRequest.Client.ComponentName, BORDER_SINGLE);
                    ConnectionRequest.Client.ComponentName = componentName;
                    ConnectionRequest.Client.InterfaceName = arg2.substr(9);
                    ChangeComponentBorder(ConnectionRequest.Client.ComponentName, BORDER_DOUBLE);
                    this->Logger()->info("Selected required interface {}:{}",
                                         componentName, ConnectionRequest.Client.InterfaceName);
                    ActivateMenuItems();
                }
            }
            else if (arg2.compare(0, 9, "Provided:") == 0) {
                if (ConnectionStarted) {
                    ChangeComponentBorder(ConnectionRequest.Server.ComponentName, BORDER_SINGLE);
                    ConnectionRequest.Server.ComponentName = componentName;
                    ConnectionRequest.Server.InterfaceName = arg2.substr(9);
                    ChangeComponentBorder(ConnectionRequest.Server.ComponentName, BORDER_DOUBLE);
                    this->Logger()->info("Selected provided interface {}:{}",
                                         componentName, ConnectionRequest.Server.InterfaceName);
                    ActivateMenuItems();
                }
            } else {
                this->Logger()->warn("Unhandled popup_selection_node: {}", args);
            }
        }
        else if (command == "node_selections_labels") {
            // Node (component) is selected -- no action implemented
            this->Logger()->info("Selected component(s): {}", args);
        }
        else if (command == "edge_selection_label") {
            // Edge (connection) is selected -- no action implemented
            this->Logger()->info("Selected connection: {}", args);
        }
        else if (command == "create_edge") {
            // Drag & drop -- not implemented (need a way to select interfaces)
            this->Logger()->warn("Create connection: {}", args);
        }
        else {
            // Other actions not implemented
            this->Logger()->info("Response: {}", UDrawResponse);
        }

        UDrawResponse = "";
        ReadyToRead.Raise();
    }
}

void mtsComponentViewer::SendAllInfo(void)
{
    // Clear any existing graph
    WriteString(UDrawPipe, "graph(new([]))\n");
    // Now, send all existing components and connections
    std::vector<std::string> processList;
    std::vector<std::string> componentList;
    componentList = ManagerComponentServices->GetNamesOfComponents();
    for (const auto& component_name : componentList) {
        {
            mtsDescriptionComponent arg;
            arg.ComponentName = component_name;
            this->AddComponentHandler(arg);
        }
    }

    std::vector<mtsDescriptionConnection> connectionList;
    connectionList = ManagerComponentServices->GetListOfConnections();
    for (const auto& connection : connectionList) {
        this->AddConnectionHandler(connection);
    }

    if (ConnectionStarted) {
        ChangeComponentBorder(ConnectionRequest.Client.ComponentName, BORDER_DOUBLE);
        ChangeComponentBorder(ConnectionRequest.Server.ComponentName, BORDER_DOUBLE);
    }
    WriteString(UDrawPipe, "menu(layout(improve_all))\n");
}

static void MakeInterfaceList(std::string &buffer, const std::string &type, const std::vector<std::string> &list)
{
    size_t i;
    if (list.size() > 0) {
        if (buffer[buffer.size()-1] != '[')
            buffer.append(", ");
        buffer.append("submenu_entry(\"");
        buffer.append(type);
        buffer.append("\", \"");
        buffer.append(type);
        buffer.append("\", [");
        for (i = 0; i < list.size(); i++) {
            buffer.append("menu_entry(\"");
            buffer.append(type+":"+list[i]);
            buffer.append("\", \"");
            buffer.append(list[i]);
            buffer.append("\")");
            if (i < list.size()-1)
                buffer.append(", ");
        }
        buffer.append("])");
    }
}

std::string mtsComponentViewer::GetComponentInUDrawGraphFormat(
    const std::string &componentName, const mtsComponentState &componentState) const
{
    std::string buffer("graph(update([new_node(\"");
    buffer.append(componentName);
    buffer.append("\",\"");
    std::string componentType("USER");
    if (mtsManagerComponentBase::IsManagerComponent(componentName))
        componentType = "SYSTEM";
    buffer.append(componentType);
    buffer.append("\",[a(\"OBJECT\",\""); 
    buffer.append(componentName);
    buffer.append("\"), a(\"INFO\", \"");
    buffer.append(componentName);
    buffer.append("\"), ");
    buffer.append(GetStateInUDrawGraphFormat(componentState));
    std::vector<std::string> requiredList, providedList;
    ManagerComponentServices->GetNamesOfInterfaces(componentName, requiredList, providedList);
    if ((componentType == "USER") || (requiredList.size() > 0) || (providedList.size() > 0)) {
        buffer.append(", m([");
        // Only allow Start/Stop of user components (but not this component)
        if ((componentType == "USER") && (componentName != GetName()))
            buffer.append("menu_entry(\"start\", \"Start\"), menu_entry(\"stop\", \"Stop\"), blank");
        MakeInterfaceList(buffer, "Required", requiredList);
        MakeInterfaceList(buffer, "Provided", providedList);
        buffer.append("])");
    }
    buffer.append("])],[]))\n");
    return buffer;
}

std::string mtsComponentViewer::GetStateInUDrawGraphFormat(const mtsComponentState &componentState) const
{
    std::string buffer("a(\"COLOR\", \"");
    if (componentState == mtsComponentState::READY)
        buffer.append("yellow");
    else if (componentState == mtsComponentState::ACTIVE)
        buffer.append("green");
    else
        buffer.append("red");
    buffer.append("\")");
    return buffer;
}

std::string mtsComponentViewer::GetConnectionInUDrawGraphFormat(const mtsDescriptionConnection &connection) const
{
    bool swapped = false;
    // If the MCS is the server, swap so that it becomes the first node (parent).  This ensures that it is displayed
    // as the top level node.
    if (mtsManagerComponentBase::IsManagerComponent(connection.Server.ComponentName)) {
        swapped = true;
    }

    std::string message("graph(update([],[new_edge(\"");
    message.append(UDrawEdgeName(connection));
    message.append("\", \"CONNECTION\", [a(\"OBJECT\", \"");
    message.append(connection.Client.InterfaceName + " -> " + connection.Server.InterfaceName);
    message.append("\"), a(\"INFO\", \"");
    message.append(connection.Client.InterfaceName + "<->" + connection.Server.InterfaceName);
    message.append("\")");

    if (swapped) {
        message.append(", a(\"_DIR\", \"first\")");
    }

    message.append("], \"");
    if (swapped)
        message.append(connection.Server.ComponentName);
    else
        message.append(connection.Client.ComponentName);

    message.append("\", \"");
    if (swapped)
        message.append(connection.Client.ComponentName);
    else
        message.append(connection.Server.ComponentName);

    message.append("\")]))\n");
    return message;
}

void mtsComponentViewer::ChangeComponentBorder(const std::string &componentName, BorderType border)
{
    if ((UDrawPipeConnected) && (componentName != "")) {
        std::string buffer("graph(change_attr([node(\"");
        buffer.append(componentName);
        buffer.append("\", [a(\"BORDER\", \"");
        if (border == BORDER_DOUBLE)
            buffer.append("double");
        else if (border == BORDER_NONE)
            buffer.append("none");
        else
            buffer.append("");  // default is single
        buffer.append("\")])]))\n");
        this->Logger()->info("Sending {}", buffer);
        WriteString(UDrawPipe, buffer);
    }
}
