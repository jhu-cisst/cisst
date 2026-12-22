// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ankur Kapoor, Anton Deguet, Ali Uneri
// Created on: 2004-04-30
//
// Copyright (c) 2004-2017 Johns Hopkins University

#include <cisstCommon/cmnXMLPath.h>

CMN_IMPLEMENT_SERVICES(cmnXMLPath);

#include <cisstCommon/cmnAssert.h>
#include <cisstCommon/cmnLog.h>

#include <cstdio>
#include <limits>

// common to libxml2 and Qt implementations
class cmnXMLPathDataBase
{
public:
    std::shared_ptr<spdlog::logger> LoggerPtr;

    inline const std::shared_ptr<spdlog::logger> & Logger(void) const {
        return this->LoggerPtr ? this->LoggerPtr : cmnLog::Logger();
    }

    // string to hold all errors
    std::string Errors;

    // access to errors
    inline const std::string & GetLastErrors(void) const {
        return this->Errors;
    }
};


#if CISST_HAS_QT_XML

#include <QFile>
#include <QDomDocument>
#include <QXmlQuery>
#include <QXmlResultItems>
#include <QXmlSchema>
#include <QXmlSchemaValidator>
#include <QAbstractMessageHandler>
#include <QRegExp>

class cmnXMLPathMessageHandler: public QAbstractMessageHandler
{
public:
    cmnXMLPathData * Data;
protected:
    void handleMessage(QtMsgType type,
                       const QString & description,
                       const QUrl & identifier,
                       const QSourceLocation & sourceLocation);
};

class cmnXMLPathData: public cmnXMLPathDataBase
{
public:
    // default ctor
    cmnXMLPathData(void):
        File(0),
        Document(0)
    {
        // give pointer to this data object to message hnadler
        this->MessageHandler.Data = this;
    }

    // default dtor
    ~cmnXMLPathData()
    {
        if (this->Document) {
            delete this->Document;
        }
        if (this->File) {
            this->File->close();
            delete this->File;
        }
    }

    // Message handler
    cmnXMLPathMessageHandler MessageHandler;

    // File used by Qt
    QFile * File;

    // Dom Document
    QDomDocument * Document;

    // set input
    void SetInputSource(const char * filename)
    {
        std::string docName = std::string("cmnXMLPath") + filename;
        this->Document = new QDomDocument(docName.c_str());
        this->File = new QFile(filename);
        if (!this->File->open(QIODevice::ReadOnly | QIODevice::Text)) {
            this->Logger()->error("SetInputSource (Qt): an error occured while opening \"{}\"", filename);
            return;
        }
        if (!this->Document->setContent(this->File)) {
            this->Logger()->error("SetInputSource (Qt): an error occured while loading \"{}\"", filename);
            this->File->close();
            return;
        }
    }

    bool ValidateWithSchema(const char * filename)
    {
        this->Errors = "";
        QXmlSchema schema;
        std::string url = "file://";
        url.append(filename);
        if (!schema.load(QUrl(url.c_str()))) {
            this->Logger()->error("ValidateWithSchema (Qt): the schema cannot be loaded \"{}\"", filename);
        }
        if (!schema.isValid()) {
            this->Logger()->error("ValidateWithSchema (Qt): the schema itself is not valid \"{}\"", filename);
            return false;
        }
        QXmlSchemaValidator validator(schema);
        validator.setMessageHandler(&MessageHandler);
        if (!validator.validate(this->Document->toByteArray())) {
            this->Logger()->error("ValidateWithSchema: using schema \"{}\", Qt reported:\n{}", filename, this->Errors);
            return false;
        }
        return true;
    }

    void AppendToErrors(QtMsgType type,
                        const QString & description,
                        const QUrl & identifier,
                        const QSourceLocation & sourceLocation) {
        std::string message;
        if (type == QtWarningMsg) {
            message = "Warning: ";
        } else {
            message = "Error: ";
        }
        QString strippedDescription = description;
        strippedDescription.remove(QRegExp("<[^>]*>"));
        message += strippedDescription.toStdString();
        message += " (";
        message += identifier.toString().toStdString();
        message += ", ";
        message += sourceLocation.uri().toString().toStdString();
        message += "\n";
        this->Logger()->debug("AppendToErrors: received: {}", message);
        this->Errors += message;
    }

    bool SaveAs(const char * filename) const
    {
        std::ofstream file(filename);
        if (!file) {
            this->Logger()->error("SaveAs (Qt): failed to open file \"{}\"", filename);
            return false;
        }
        file << this->Document->toString().toStdString();
        file.close();
        return true;
    }

    bool Exists(const char * context) const
    {
        std::string query = "data(";
        query.append(context);
        query.append(")");
        QXmlQuery qquery;
        QXmlResultItems results;
        qquery.setFocus(this->Document->toString());
        qquery.setQuery(query.c_str());
        if (!qquery.isValid()) {
            return false;
        }
        qquery.evaluateTo(&results);
        if (results.hasError()) {
            return false;
        }
        QXmlItem result = results.next();
        if (result.isNull()) {
            return false;
        }
        return true;
    }

    // generic string get
    bool GetXMLValueStdString(const char * context, const char * XPath, std::string & storage)
    {
        std::string query = "data(";
        query.append(context);
        query.append("/");
        query.append(XPath);
        query.append(")");
        return this->QueryStdString(query.c_str(), storage);
    }

    bool QueryStdString(const char * query, std::string & storage)
    {
        QXmlQuery qquery;
        QXmlResultItems results;
        qquery.setFocus(this->Document->toString());
        qquery.setQuery(query);
        if (!qquery.isValid()) {
            this->Logger()->error("GetXMLValueStdString (Qt): invalid query [{}]", query);
            return false;
        }
        qquery.evaluateTo(&results);
        if (results.hasError()) {
            this->Logger()->error("GetXMLValueStdString (Qt): query result has errors [{}]", query);
            return false;
        }
        bool attributeFound = false;
        for (QXmlItem result = results.next(); !result.isNull(); result = results.next()) {
            storage = result.toAtomicValue().toString().toStdString();
            attributeFound = true;
            this->Logger()->debug("GetXMLValueStdString (Qt): query [{}] Content [{}]", query, storage);
        }
        return attributeFound;
    }

    bool SetXMLValueStdString(const char * CMN_UNUSED(context), const char * CMN_UNUSED(XPath), const std::string & CMN_UNUSED(storage))
    {
        this->Logger()->error("SetXMLValueStdString: not implemented for Qt yet");
        return false;
    }
};


void cmnXMLPathMessageHandler::handleMessage(QtMsgType type,
                                             const QString & description,
                                             const QUrl & identifier,
                                             const QSourceLocation & sourceLocation) {
    this->Data->AppendToErrors(type, description, identifier, sourceLocation);
}


#else

#include <libxml/tree.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>
#include <libxml/xpathInternals.h>
#include <libxml/xmlschemas.h>

// error and warning handlers
void cmnXMLPathErrorFunc(void * context, const char * format, const char * message);
void cmnXMLPathWarningFunc(void * context, const char * format, const char * message);

class cmnXMLPathData: public cmnXMLPathDataBase
{
public:
    // Libxml2 document source
    xmlDocPtr Document;

    // Xpath context used by libxml2
    xmlXPathContextPtr XPathContext;

    cmnXMLPathData(void):
        Document(0),
        XPathContext(0)
    {};

    ~cmnXMLPathData() {
        if (this->XPathContext != 0) {
            xmlXPathFreeContext(this->XPathContext);
        }
        if (this->Document != 0) {
            xmlFreeDoc(this->Document);
        }
    }

    // set input
    void SetInputSource(const char * filename)
    {
        this->Document = xmlParseFile(filename);
        if (this->Document == 0) {
            this->Logger()->error("SetInputSource (libxml2): an error occured while parsing \"{}\"", filename);
        }
        CMN_ASSERT(this->Document != 0);

        this->XPathContext = xmlXPathNewContext(this->Document);
        if (this->XPathContext == 0) {
            this->Logger()->error("SetInputSource (libxml2): an error occured while parsing \"{}\"", filename);
            xmlFreeDoc(this->Document);
        }
        CMN_ASSERT(this->XPathContext != 0);
    }

    // schema validation
    bool ValidateWithSchema(const char * filename)
    {
        this->Errors = "";
        xmlDocPtr schemaDoc = xmlReadFile(filename, NULL, XML_PARSE_NONET);
        if (schemaDoc == 0) {
            this->Logger()->error("ValidateWithSchema (libxml2): the schema cannot be loaded or is not well-formed \"{}\"", filename);
            return false;
        }
        xmlSchemaParserCtxtPtr parserContext = xmlSchemaNewDocParserCtxt(schemaDoc);
        if (parserContext == 0) {
            this->Logger()->error("ValidateWithSchema (libxml2): unable to create a parser context for the schema \"{}\"", filename);
            xmlFreeDoc(schemaDoc);
            return false;
        }
        xmlSchemaPtr schema = xmlSchemaParse(parserContext);
        if (schema == 0) {
            this->Logger()->error("ValidateWithSchema (libxml2): the schema itself is not valid \"{}\"", filename);
            xmlSchemaFreeParserCtxt(parserContext);
            xmlFreeDoc(schemaDoc);
            return false;
        }
        xmlSchemaValidCtxtPtr validationContext = xmlSchemaNewValidCtxt(schema);
        if (validationContext == 0) {
            this->Logger()->error("ValidateWithSchema (libxml2): unable to create a validation context for the schema \"{}\"", filename);
            xmlSchemaFree(schema);
            xmlSchemaFreeParserCtxt(parserContext);
            xmlFreeDoc(schemaDoc);
            return false;
        }
        xmlSchemaSetValidErrors(validationContext,
                                (xmlValidityErrorFunc) cmnXMLPathErrorFunc,
                                (xmlValidityWarningFunc) cmnXMLPathWarningFunc, this);
        int isValid = (xmlSchemaValidateDoc(validationContext, this->Document) == 0);
        xmlSchemaFreeValidCtxt(validationContext);
        xmlSchemaFree(schema);
        xmlSchemaFreeParserCtxt(parserContext);
        xmlFreeDoc(schemaDoc);
        if (!isValid) {
            this->Logger()->error("ValidateWithSchema: using schema \"{}\", libxml2 reported:\n{}", filename, this->Errors);
        }
        return isValid ? true : false;
    }

    void AppendToErrors(const std::string & prefix, const char * format, const char * message)
    {
        char formatted[1024];
        std::snprintf(formatted, sizeof(formatted), format ? format : "%s", message ? message : "");
        const std::string entry = prefix + formatted;
        this->Logger()->debug("AppendToErrors: received: {}", entry);
        this->Errors += entry;
    }

    // save to file
    bool SaveAs(const char * filename) const
    {
        if (xmlSaveFile(filename, this->Document) <= 0) {
            this->Logger()->error("SaveAs (libxml2): failed to open file \"{}\"", filename);
            return false;
        }
        return true;
    }

    // test if path exists
    bool Exists(const char * context)
    {
        /* Evaluate xpath expression */
        /* first we need to concat the context and Xpath to fit libxml standard. context is fixed at
           document root in libxml2 */
        std::string query("");
        if (context[0] != '\0') {
            query += "/";
            query += context;
        }

        /* Evaluate xpath expression */
        xmlXPathObjectPtr xpathObj = xmlXPathEvalExpression(reinterpret_cast<const xmlChar *>(query.c_str()),
                                                            this->XPathContext);
        if (xpathObj != 0) {
            xmlNodeSetPtr nodes = xpathObj->nodesetval;
            unsigned int size = (nodes)? nodes->nodeNr: 0;
            return (size > 0);
        }
        return false;
    }

    // generic string get
    bool GetXMLValueStdString(const char * context, const char * XPath, std::string & storage)
    {
        /* Evaluate xpath expression */
        /* first we need to concat the context and Xpath to fit libxml standard. context is fixed at
           document root in libxml2 */
        std::string query("");
        if (context[0] != '\0')
        {
            query += "/";
            query += context;
            query += "/";
        }
        query += XPath;
        return this->QueryStdString(query.c_str(), storage);
    }

    bool QueryStdString(const char * query, std::string & storage)
    {
        /* Evaluate xpath expression */
        xmlXPathObjectPtr xpathObj = xmlXPathEvalExpression(reinterpret_cast<const xmlChar *>(query),
                                                            this->XPathContext);
        bool attributeFound = false;
        if (xpathObj != 0) {
            xmlNodePtr currentNode;
            xmlNodeSetPtr nodes = xpathObj->nodesetval;
            unsigned int size = (nodes)? nodes->nodeNr: 0;
            unsigned int i;
            for (i = 0; i < size; ++i) {
                CMN_ASSERT(nodes->nodeTab[i] != 0);
                if (nodes->nodeTab[i]->type == XML_ATTRIBUTE_NODE || nodes->nodeTab[i]->type == XML_ELEMENT_NODE) {
                    currentNode = nodes->nodeTab[i];
                    xmlChar * xmlCharPointer = xmlNodeGetContent(currentNode);
                    if (xmlCharPointer) {
                        storage.assign(reinterpret_cast<char *>(xmlCharPointer));
                        attributeFound = true;
                        this->Logger()->debug("QueryStdString (libxml2): query [{}] Node name [{}] Content [{}]",
                                              query, reinterpret_cast<const char *>(currentNode->name), storage);
                        xmlFree(xmlCharPointer);
                    }
                }
                else {
                    currentNode = nodes->nodeTab[i];
                    this->Logger()->warn("QueryStdString (libxml2): node is not attribute node [{}] Node name [{}]",
                                         query, reinterpret_cast<const char *>(currentNode->name));
                }
            }
            if (size == 0 && xpathObj->type == XPATH_NUMBER) {
                std::stringstream output;
                output << xpathObj->floatval;
                storage = output.str();
                attributeFound = true;
            }
        }
        if (!attributeFound) {
            this->Logger()->debug("QueryStdString (libxml2): no result for query [{}]", query);
            return false;
        }
        return true;
    }

    // set value
    bool SetXMLValueStdString(const char * context, const char * XPath, const std::string & storage)
    {
        /* Evaluate xpath expression */
        /* first we need to concat the context and Xpath to fit libxml standard. context is fixed at
           document root in libxml2 */
        std::string xpathlibxml("/");
        xpathlibxml += context;
        xpathlibxml += "/";
        xpathlibxml += XPath;
        xmlXPathObjectPtr xpathObj = xmlXPathEvalExpression(reinterpret_cast<const xmlChar *>(xpathlibxml.c_str()),
                                                            this->XPathContext);
        if (xpathObj != 0) {
            xmlNodePtr currentNode;
            xmlNodeSetPtr nodes = xpathObj->nodesetval;
            int size = (nodes)? nodes->nodeNr: 0;
            int i;

            for (i = size - 1; i >= 0; i--) {
                CMN_ASSERT(nodes->nodeTab[i] != 0);
                if (nodes->nodeTab[i]->type == XML_ATTRIBUTE_NODE) {
                    xmlNodeSetContent(nodes->nodeTab[i], reinterpret_cast<const xmlChar *>(storage.c_str()));
                    this->Logger()->debug("SetXMLValueStdString (libxml2): write Xpath [{}] Node name [{}] Content [{}]",
                                          XPath, reinterpret_cast<const char *>(nodes->nodeTab[i]->name), storage);
                }
                else if (nodes->nodeTab[i]->type != XML_NAMESPACE_DECL) {
                    nodes->nodeTab[i] = 0;
                } else {
                    currentNode = nodes->nodeTab[i];
                    this->Logger()->warn("SetXMLValueStdString (libxml2): node is not attribute node [{}] Node name [{}]",
                                         XPath, reinterpret_cast<const char *>(currentNode->name));
                }
            }
            return true;
        }
        this->Logger()->warn("SetXMLValueStdString (libxml2): unable to match the location path [{}]", XPath);
        return false;
    }
};


void cmnXMLPathErrorFunc(void * context, const char * format, const char * message)
{
    cmnXMLPathData * data = reinterpret_cast<cmnXMLPathData *>(context);
    data->AppendToErrors("Error: ", format, message);
}

void cmnXMLPathWarningFunc(void * context, const char * format, const char * message)
{
    cmnXMLPathData * data = reinterpret_cast<cmnXMLPathData *>(context);
    data->AppendToErrors("Warning: ", format, message);
}

#endif




cmnXMLPath::cmnXMLPath():
    Data(0)
{
    this->Data = new cmnXMLPathData();
    this->Data->LoggerPtr = this->Logger();
}


cmnXMLPath::~cmnXMLPath()
{
    if (this->Data) {
        delete this->Data;
    }
}


void cmnXMLPath::SetInputSource(const char * filename)
{
    this->Data->SetInputSource(filename);
}


void cmnXMLPath::SetInputSource(const std::string & fileName)
{
    this->SetInputSource(fileName.c_str());
}


bool cmnXMLPath::ValidateWithSchema(const char * filename)
{
    return this->Data->ValidateWithSchema(filename);
}


bool cmnXMLPath::ValidateWithSchema(const std::string & fileName)
{
    return this->ValidateWithSchema(fileName.c_str());
}


const std::string & cmnXMLPath::GetLastErrors(void) const
{
    return this->Data->GetLastErrors();
}


bool cmnXMLPath::SaveAs(const char * filename) const
{
    return this->Data->SaveAs(filename);
}


bool cmnXMLPath::SaveAs(const std::string & filename) const
{
    return this->SaveAs(filename.c_str());
}


void cmnXMLPath::PrintValue(std::ostream & outputStream, const char * context, const char * XPath)
{
    std::string str;
    if (GetXMLValue(context, XPath, str) == false) {
        this->Logger()->warn("PrintValue: no nodes matched the location path [{}]", XPath);
    } else {
        outputStream << str << std::endl;
    }
}


// -------------------- methods to set/get bool ---------------------
bool cmnXMLPathConvertFromStdString(std::string & storage, bool & value)
{
    std::transform(storage.begin(), storage.end(), storage.begin(), ::toupper);
    if (storage == "FALSE") {
        value = false;
        return true;
    } else if (storage == "TRUE") {
        value = true;
        return true;
    } else {
        return false;
    }
    return false;
}


bool cmnXMLPath::Exists(const char * context)
{
    return this->Data->Exists(context);
}


bool cmnXMLPath::GetXMLValue(const char * context, const char * XPath, bool & value)
{
    std::string storage;
    if (!this->Data->GetXMLValueStdString(context, XPath, storage)) {
        return false;
    }
    return cmnXMLPathConvertFromStdString(storage, value);
}


bool cmnXMLPath::GetXMLValue(const char * context, const char * XPath, bool & value, const bool & valueIfMissing)
{
    bool ret_value;
    bool tmp_value;
    ret_value = GetXMLValue(context, XPath, tmp_value);
    if (ret_value) {
        value = tmp_value;
    } else {
        value = valueIfMissing;
    }
    return ret_value;
}


bool cmnXMLPath::Query(const char * query, bool & value)
{
    std::string storage;
    if (!this->Data->QueryStdString(query, storage)) {
        return false;
    }
    return cmnXMLPathConvertFromStdString(storage, value);
}


bool cmnXMLPath::SetXMLValue(const char * context, const char * XPath, const bool & value)
{
    std::string storage((value)?"true":"false");
    return this->Data->SetXMLValueStdString(context, XPath, storage);

}


// -------------------- methods to set/get int ---------------------
bool cmnXMLPath::GetXMLValue(const char * context, const char * XPath, int & value)
{
    std::string storage;
    if (this->Data->GetXMLValueStdString(context, XPath, storage)) {
        value = atoi(storage.c_str());
        return true;
    }
    return false;
}


bool cmnXMLPath::GetXMLValue(const char * context, const char * XPath, int & value, const int & valueIfMissing)
{
    bool ret_value;
    int tmp_value;
    ret_value = GetXMLValue(context, XPath, tmp_value);
    if (ret_value) {
        value = tmp_value;
    } else {
        value = valueIfMissing;
    }
    return ret_value;
}


bool cmnXMLPath::Query(const char * query, int & value)
{
    std::string storage;
    if (this->Data->QueryStdString(query, storage)) {
        value = atoi(storage.c_str());
        return true;
    }
    return false;
}


bool cmnXMLPath::SetXMLValue(const char * context, const char * XPath, const int & value)
{
    return this->Data->SetXMLValueStdString(context, XPath, fmt::format("{}", value));
}


// -------------------- methods to set/get double ---------------------
bool cmnXMLPathConvertFromStdString(std::string & storage, double & value)
{
    // special treatment for select floating points eps, -Inf & Inf
    std::transform(storage.begin(), storage.end(), storage.begin(), ::toupper);
    if ((storage == "INF") || (storage == "1.#INF")) {
        value = std::numeric_limits<double>::infinity();
    } else if ((storage == "-INF") || (storage == "1.#INF")) {
        value = -1.0 * std::numeric_limits<double>::infinity();
    } else if (storage == "EPS") {
        value = std::numeric_limits<double>::epsilon();
    } else {
        value = atof(storage.c_str());
    }
    return true;
}


bool cmnXMLPath::GetXMLValue(const char * context, const char * XPath, double & value)
{
    std::string storage;
    if (!this->Data->GetXMLValueStdString(context, XPath, storage)) {
        return false;
    }
    return cmnXMLPathConvertFromStdString(storage, value);
}


bool cmnXMLPath::GetXMLValue(const char * context, const char * XPath, double & value, const double & valueIfMissing)
{
    bool ret_value;
    double tmp_value;
    ret_value = GetXMLValue(context, XPath, tmp_value);
    if (ret_value) {
        value = tmp_value;
    } else {
        value = valueIfMissing;
    }
    return ret_value;
}


bool cmnXMLPath::Query(const char * query, double & value)
{
    std::string storage;
    if (!this->Data->QueryStdString(query, storage)) {
        return false;
    }
    return cmnXMLPathConvertFromStdString(storage, value);
}


bool cmnXMLPath::SetXMLValue(const char * context, const char * XPath, const double & value)
{
    std::string storage;
    if (value == std::numeric_limits<double>::infinity()) {
        storage = "INF";
    } else if (value == -1.0 * std::numeric_limits<double>::infinity()) {
        storage = "-INF";
    } else if (fabs(value) < 1e-3) {
        storage = fmt::format("{:g}", value);
    } else {
        storage = fmt::format("{:f}", value);
    }
    return this->Data->SetXMLValueStdString(context, XPath, storage);
}


// -------------------- methods to set/get std::string ---------------------
bool cmnXMLPath::GetXMLValue(const char * context, const char * XPath, std::string & storage)
{
    storage.clear();
    return this->Data->GetXMLValueStdString(context, XPath, storage);
}


bool cmnXMLPath::GetXMLValue(const char * context, const char * XPath, std::string & value, const std::string & valueIfMissing)
{
    bool ret_value;
    std::string tmp_value;
    ret_value = GetXMLValue(context, XPath, tmp_value);
    if (ret_value) {
        value = tmp_value;
    } else {
        value = valueIfMissing;
    }
    return ret_value;
}


bool cmnXMLPath::Query(const char * query, std::string & storage)
{
    storage = "";
    return this->Data->QueryStdString(query, storage);
}


bool cmnXMLPath::SetXMLValue(const char * context, const char * XPath, const std::string & storage)
{
    return this->Data->SetXMLValueStdString(context, XPath, storage);
}
