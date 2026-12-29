// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2010-09-06
//
// Copyright (c) 2010-2024 Johns Hopkins University

#include "cdgClass.h"
#include "cdgInline.h"


cdgClass::cdgClass(size_t lineNumber):
    cdgScope("class", lineNumber)
{
    cdgField * field;
    field = this->AddField("name", "", true,
                           "name of the generated C++ class");
    CMN_ASSERT(field);
    field = this->AddField("attribute", "", false,
                           "string placed between 'class' and the class name (e.g. CISST_EXPORT)");
    CMN_ASSERT(field);

    field = this->AddField("ctor-all-members", "false", false,
                           "adds a constructor requiring an initial value for each member");
    CMN_ASSERT(field);
    field->AddPossibleValue("true");
    field->AddPossibleValue("false");

    field = this->AddField("virtual-dtor", "false", false,
                           "make the destructor virtual");
    CMN_ASSERT(field);
    field->AddPossibleValue("true");
    field->AddPossibleValue("false");

    field = this->AddField("generate-human-readable", "true", false,
                           "generate the code for std::string _type.HumanReadable(void), set this to false to provide own implementation");
    CMN_ASSERT(field);
    field->AddPossibleValue("true");
    field->AddPossibleValue("false");

    field = this->AddField("namespace", "", false,
                           "namespace for the class");
    CMN_ASSERT(field);

    field = this->AddField("mts-proxy", "true", false,
                           "generate the code to create a cisstMultiTask proxy, set this to false to avoid proxy generation or \"declaration-only\" to manually instantiate the proxy in a different source file (.cpp)");
    CMN_ASSERT(field);
    field->AddPossibleValue("true");
    field->AddPossibleValue("declaration-only");
    field->AddPossibleValue("false");

    this->AddKnownScope(*this);

    cdgBaseClass newBaseClass(0);
    this->AddSubScope(newBaseClass);

    cdgTypedef newTypedef(0);
    this->AddSubScope(newTypedef);

    cdgMember newMember(0);
    this->AddSubScope(newMember);

    cdgEnum newEnum(0);
    this->AddSubScope(newEnum);

    cdgInline newInline(0, cdgInline::CDG_INLINE_HEADER);
    this->AddSubScope(newInline);

    cdgInline newCode(0, cdgInline::CDG_INLINE_CODE);
    this->AddSubScope(newCode);
}


cdgScope::Type cdgClass::GetScope(void) const
{
    return cdgScope::CDG_CLASS;
}


std::shared_ptr<cdgScope> cdgClass::Create(size_t lineNumber) const
{
    return std::make_shared<cdgClass>(lineNumber);
}


bool cdgClass::Validate(std::string & CMN_UNUSED(errorMessage))
{
    for (const auto& item : Scopes) {
        cdgMember* memberPtr = dynamic_cast<cdgMember*>(item.get());
        if (memberPtr) {
            Members.push_back(memberPtr);
            continue;
        }
    
        cdgBaseClass* baseClassPtr = dynamic_cast<cdgBaseClass*>(item.get());
        if (baseClassPtr) {
            BaseClasses.push_back(baseClassPtr);
            continue;
        }

        cdgTypedef* typedefPtr = dynamic_cast<cdgTypedef*>(item.get());
        if (typedefPtr) {
            Typedefs.push_back(typedefPtr);
            continue;
        }

        cdgEnum* enumPtr = dynamic_cast<cdgEnum*>(item.get());
        if (enumPtr) {
            Enums.push_back(enumPtr);
            continue;
        }
    }

    for (size_t index = 0; index < Members.size(); index++) {
        Members[index]->ClassName = this->ClassWithNamespace();
    }
    for (size_t index = 0; index < Enums.size(); index++) {
        Enums[index]->ClassName = this->ClassWithNamespace();
    }

    return true;
}


void cdgClass::GenerateHeader(std::ostream & outputStream) const
{
    GenerateLineComment(outputStream);
    const std::string className = this->GetFieldValue("name");
    const std::string classNamespace = this->GetFieldValue("namespace");
    const std::string mtsProxy = this->GetFieldValue("mts-proxy");

    size_t index;

    // class definition
    if (classNamespace != "") {
        outputStream << "namespace " << classNamespace << " {" << std::endl;
    }
    outputStream << "class " << this->GetFieldValue("attribute") << " " << className;

    if (BaseClasses.size() != 0) {
        outputStream << ": ";
    }
    for (index = 0; index < BaseClasses.size(); index++) {
        BaseClasses[index]->GenerateHeaderInheritance(outputStream);
        if (index != (BaseClasses.size() - 1)) {
            outputStream << ", ";
        }
    }
    outputStream << std::endl
                 << "{" << std::endl;

    // constructors and destructor
    outputStream << " /* default constructors and destructors. */" << std::endl
                 << " public:" << std::endl
                 << "    " << className << "(void);" << std::endl
                 << "    " << className << "(const " << this->GetFieldValue("name") << " & other);" << std::endl
                 << "    " << className << " & operator = (const " << className << " & other);" << std::endl;
    if (this->GetFieldValue("virtual-dtor") == "true") {
        outputStream << "    virtual ~";
    } else {
        outputStream << "    ~";
    }
    outputStream << className << "();" << std::endl << std::endl;

    // generate code for all scopes
    for (index = 0; index < Scopes.size(); index++) {
        Scopes[index]->GenerateHeader(outputStream);
    }

    // create a constructor that requires all data members to be
    // initialized.  Must appear after all scope code since this might
    // require some user defined enum and/or typedef
    if (this->GetFieldValue("ctor-all-members") == "true" && Members.size() > 0) {
        outputStream << std::endl
                     << " public:" << std::endl
                     << "    /* ctor-all-member is set to: true */" << std::endl
                     << "    " << className << "(";
        std::string memberName, memberType;
        for (index = 0; index < Members.size(); index++) {
            memberName = Members[index]->GetFieldValue("name");
            memberType = Members[index]->GetFieldValue("type");
            outputStream << "const " << memberType << " & new" << memberName;
            if (index != (Members.size() - 1)) {
                outputStream << ", ";
            }
        }
        outputStream << ");" << std::endl;
    }

    // methods declaration
    GenerateDataMethodsHeader(outputStream);

    outputStream << "}; // " << className << std::endl;

    if (classNamespace != "") {
        outputStream << "}; // end of namespace " << classNamespace << std::endl;
    }

    // make sure mts proxy is registered, use namespace if any
    if (mtsProxy != "false") {
        outputStream << std::endl
                     << "// mts-proxy set to " << mtsProxy << std::endl;
        if (classNamespace != "") {
            outputStream << "typedef mtsGenericObjectProxy<" << classNamespace << "::" << className << "> " << classNamespace << "_" << className << "Proxy;" << std::endl
                         << "CMN_DECLARE_SERVICES_INSTANTIATION(" << classNamespace << "_" << className << "Proxy);" << std::endl;
        } else {
            outputStream << "typedef mtsGenericObjectProxy<" << className << "> " << className << "Proxy;" << std::endl
                         << "CMN_DECLARE_SERVICES_INSTANTIATION(" << className << "Proxy);" << std::endl;
        }
        outputStream << std::endl;
    }

    // declaration of all global functions
    GenerateDataFunctionsHeader(outputStream);

    // global functions for enums have to be declared after the enum is defined
    const std::string classWithNamespace = this->ClassWithNamespace();
    for (index = 0; index < Enums.size(); ++index) {
        Enums[index]->GenerateDataFunctionsHeader(outputStream, this->GetFieldValue("attribute"));
    }

}


void cdgClass::GenerateDataMethodsHeader(std::ostream & outputStream) const
{
    std::string overrides = "";
    std::string readableOverride = "";
    // is-data indicates traits support, not the presence of virtual methods.
    // Only known interfaces guarantee that these declarations override a base.
    for (size_t index = 0; index < BaseClasses.size(); index++) {
        const auto & type = BaseClasses[index]->GetFieldValue("type");
        if (type == "mtsGenericObject" || type.rfind("mtsGenericObjectProxy<", 0) == 0) {
            overrides = " override";
            readableOverride = " override";
        } else if (type == "cmnRegisteredObject") {
            readableOverride = " override";
        }
    }

    std::string name = this->GetFieldValue("name");
    outputStream << "    /* default data methods */" << std::endl
                 << " public:" << std::endl
                 << "    void Copy(const " << name << " & source);" << std::endl
                 << "    void SerializeBinary(std::ostream & outputStream) const CISST_THROW(std::runtime_error)" << overrides << ";" << std::endl
                 << "    void DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat) CISST_THROW(std::runtime_error)" << overrides << ";" << std::endl
                 << "    void SerializeText(std::ostream & outputStream, const char delimiter = ',') const CISST_THROW(std::runtime_error)" << overrides << ";" << std::endl
                 << "    std::string SerializeDescription(const char delimiter = ',', const std::string & userDescription = \"\") const" << overrides << ";" << std::endl
                 << "    void DeSerializeText(std::istream & inputStream, const char delimiter = ',') CISST_THROW(std::runtime_error)" << overrides << ";" << std::endl
                 << "    std::string HumanReadable(void) const" << readableOverride << ";" << std::endl
                 << "    void SerializeTextJSON(Json::Value & jsonValue) const" << overrides << ";" << std::endl
                 << "    void DeSerializeTextJSON(const Json::Value & jsonValue) CISST_THROW(std::runtime_error)" << overrides << ";" << std::endl
                 << std::endl;
}


void cdgClass::GenerateCode(std::ostream & outputStream) const
{
    GenerateLineComment(outputStream);

    // if we need instantiation for mts proxy
    const std::string className = this->GetFieldValue("name");
    const std::string classNamespace = this->GetFieldValue("namespace");
    const std::string mtsProxy = this->GetFieldValue("mts-proxy");

    if (mtsProxy == "true") {
        outputStream << std::endl
                     << "// mts-proxy set to " << mtsProxy << std::endl;
        if (classNamespace != "") {
            outputStream << "CMN_IMPLEMENT_SERVICES_TEMPLATED(" << classNamespace << "_" << className << "Proxy);" << std::endl;
        } else {
            outputStream << "CMN_IMPLEMENT_SERVICES_TEMPLATED(" << className << "Proxy);" << std::endl;
        }
        outputStream << std::endl;
    }

    size_t index;
    GenerateConstructorsCode(outputStream);

    for (index = 0; index < Members.size(); index++) {
        Members[index]->GenerateCode(outputStream);
    }

    GenerateDataFunctionsCode(outputStream);
}


void cdgClass::GenerateConstructorsCode(std::ostream & outputStream) const
{
    size_t index;

    std::stringstream defaultConstructor;
    std::stringstream copyConstructor;
    std::stringstream assignOperator;
    std::stringstream membersConstructor;

    // default and copy constructors
    const std::string name = this->GetFieldValue("name");
    const std::string classWithNamespace = this->ClassWithNamespace();
    bool commaNeeded = false;

    defaultConstructor << classWithNamespace << "::" << name << "(void)";
    copyConstructor    << classWithNamespace << "::" << name << "(const "
                       << name << " & " << CMN_UNUSED_wrapped("other") << ")";
    assignOperator     << classWithNamespace << " & " << classWithNamespace
                       << "::operator = (const "
                       << name << " & " << CMN_UNUSED_wrapped("other") << ")" << std::endl
                       << "{" << std::endl;
    membersConstructor << classWithNamespace << "::" << name << "(";
    std::string memberName, memberType;
    for (index = 0; index < Members.size(); index++) {
        if (commaNeeded) {
            membersConstructor << ", ";
        }
        memberName = Members[index]->GetFieldValue("name");
        memberType = Members[index]->GetFieldValue("type");
        membersConstructor << "const " << memberType << " & new" << memberName;
        commaNeeded = true;
    }
    membersConstructor << ")";

    if ((BaseClasses.size() + Members.size())!= 0) {
        defaultConstructor << ":";
        copyConstructor    << ":";
        membersConstructor << ":";
    }
    defaultConstructor << std::endl;
    copyConstructor    << std::endl;
    membersConstructor << std::endl;
    commaNeeded = false;
    for (index = 0; index < BaseClasses.size(); index++) {
        if (commaNeeded) {
            defaultConstructor << "    , ";
            copyConstructor    << "    , ";
            membersConstructor << "    , ";
        } else {
            defaultConstructor << "    ";
            copyConstructor    << "    ";
            membersConstructor << "    ";
        }
        defaultConstructor << BaseClasses[index]->GetFieldValue("type") << "()" << std::endl;
        copyConstructor    << BaseClasses[index]->GetFieldValue("type") << "(other)" << std::endl;
        assignOperator     << "    "
                           << BaseClasses[index]->GetFieldValue("type") << "::operator = (other);" << std::endl;
        membersConstructor << BaseClasses[index]->GetFieldValue("type") << "()" << std::endl;
        commaNeeded = true;
    }
    for (index = 0; index < Members.size(); index++) {
        // can use member initialization except for arrays
        if (!Members[index]->IsCArray) {
            if (commaNeeded) {
                defaultConstructor << "    , ";
                copyConstructor    << "    , ";
                membersConstructor << "    , ";
            } else {
                defaultConstructor << "    ";
                copyConstructor    << "    ";
                membersConstructor << "    ";
            }
            memberName = Members[index]->MemberName;
            defaultConstructor << memberName << "(" << Members[index]->GetFieldValue("default") << ")" << std::endl;
            copyConstructor    << memberName << "(other." << memberName << ")" << std::endl;
            assignOperator     << "    "
                               << memberName << " = other." << memberName << ";" << std::endl;
            membersConstructor << memberName << "(new" << Members[index]->GetFieldValue("name") << ")" << std::endl;
            commaNeeded = true;
        }
    }

    defaultConstructor << "{}" << std::endl << std::endl;
    copyConstructor    << "{}" << std::endl << std::endl;
    assignOperator     << "    return *this;" << std::endl
                       << "}"  << std::endl << std::endl;
    membersConstructor << "{}" << std::endl << std::endl;

    outputStream << defaultConstructor.str();
    outputStream << copyConstructor.str();
    outputStream << assignOperator.str();
    if (this->GetFieldValue("ctor-all-members") == "true") {
        outputStream << membersConstructor.str();
    }

    // destructor
    outputStream << classWithNamespace << "::~" << name << "(void)"
                 << "{}" << std::endl << std::endl;
}


void cdgClass::GenerateDataFunctionsHeader(std::ostream & outputStream) const
{
    const std::string name = this->ClassWithNamespace();
    const std::string attribute = this->GetFieldValue("attribute");
    outputStream << "/* data functions */" << std::endl
                 << "template <> class cmnData<" << name << " , void> {" << std::endl
                 << "public: " << std::endl
                 << "    enum {IS_SPECIALIZED = 1};" << std::endl
                 << "    typedef " << name << " DataType;" << std::endl
                 << "    static void Copy(DataType & data, const DataType & source) {" << std::endl
                 << "        data.Copy(source);" << std::endl
                 << "    }" << std::endl
                 << "    static std::string SerializeDescription(const DataType & data, const char delimiter = ',', const std::string & userDescription = \"\") {" << std::endl
                 << "        return data.SerializeDescription(delimiter, userDescription);" << std::endl
                 << "    }" << std::endl
                 << "    static void SerializeBinary(const DataType & data, std::ostream & outputStream) CISST_THROW(std::runtime_error) {" << std::endl
                 << "        data.SerializeBinary(outputStream);" << std::endl
                 << "    }" << std::endl
                 << "    static void DeSerializeBinary(DataType & data, std::istream & inputStream, const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat) CISST_THROW(std::runtime_error) {" << std::endl
                 << "        data.DeSerializeBinary(inputStream, localFormat, remoteFormat);" << std::endl
                 << "    }" << std::endl
                 << "    static void SerializeText(const DataType & data, std::ostream & outputStream, const char delimiter = ',') CISST_THROW(std::runtime_error) {" << std::endl
                 << "        data.SerializeText(outputStream, delimiter);" << std::endl
                 << "    }" << std::endl
                 << "    static void DeSerializeText(DataType & data, std::istream & inputStream, const char delimiter = ',') CISST_THROW(std::runtime_error) {" << std::endl
                 << "        data.DeSerializeText(inputStream, delimiter);" << std::endl
                 << "    }" << std::endl
                 << "    static std::string HumanReadable(const DataType & data) {" << std::endl
                 << "        return data.HumanReadable();" << std::endl
                 << "    }" << std::endl
                 << "};" << std::endl
                 << "inline std::ostream & operator << (std::ostream & outputStream, const " << name << " & data) {" << std::endl
                 << "    outputStream << cmnData<" << name << " >::HumanReadable(data);" << std::endl
                 << "    return outputStream;" << std::endl
                 << "}" << std::endl
                 << "template <> void " << attribute << " cmnDataJSON<" << name << " , void>::SerializeText(const " << name << " & data, Json::Value & jsonValue);" << std::endl
                 << "template <> void " << attribute << " cmnDataJSON<" << name << " , void>::DeSerializeText(" << name << " & data, const Json::Value & jsonValue) CISST_THROW(std::runtime_error);" << std::endl;
}


void cdgClass::GenerateDataFunctionsCode(std::ostream & outputStream) const
{
    size_t index;
    std::string name, type;
    const std::string className = this->ClassWithNamespace();

    outputStream << "/* data functions */" << std::endl;

    outputStream << "void " << className << "::Copy(const " << className << " & " << CMN_UNUSED_wrapped("source__cdg") << ") {" << std::endl;
    for (index = 0; index < BaseClasses.size(); index++) {
        if (BaseClasses[index]->GetFieldValue("is-data") == "true") {
            type = BaseClasses[index]->GetFieldValue("type");
            outputStream << "    cmnData<" << type << " >::Copy(*this, source__cdg);" << std::endl;
        }
    }
    for (index = 0; index < Members.size(); index++) {
        if (Members[index]->GetFieldValue("is-data") == "true") {
            type = Members[index]->GetFieldValue("type");
            name = Members[index]->MemberName;
            outputStream << "    cmnData<" << type << " >::Copy" << "(this->" << name << ", source__cdg." << name << ");" << std::endl;
        }
    }
    outputStream << "}" << std::endl;



    outputStream << "void " << className << "::SerializeBinary(std::ostream & " << CMN_UNUSED_wrapped("outputStream__cdg") << ") const CISST_THROW(std::runtime_error) {" << std::endl;
    for (index = 0; index < BaseClasses.size(); index++) {
        if (BaseClasses[index]->GetFieldValue("is-data") == "true") {
            type = BaseClasses[index]->GetFieldValue("type");
            outputStream << "    " << type << "::SerializeBinary(outputStream__cdg);" << std::endl;
        }
    }
    for (index = 0; index < Members.size(); index++) {
        if (Members[index]->GetFieldValue("is-data") == "true") {
            type = Members[index]->GetFieldValue("type");
            name = Members[index]->MemberName;
            outputStream << "    cmnData<" << type << " >::SerializeBinary" << "(this->" << name << ", outputStream__cdg);" << std::endl;
        }
    }
    outputStream << "}" << std::endl;



    outputStream << "void " << className << "::DeSerializeBinary(std::istream & " << CMN_UNUSED_wrapped("inputStream__cdg") << "," << std::endl
                 << "                                            const cmnDataFormat & " << CMN_UNUSED_wrapped("localFormat") << "," << std::endl
                 << "                                            const cmnDataFormat & " << CMN_UNUSED_wrapped("remoteFormat") << ") CISST_THROW(std::runtime_error) {"<< std::endl;
    for (index = 0; index < BaseClasses.size(); index++) {
        if (BaseClasses[index]->GetFieldValue("is-data") == "true") {
            type = BaseClasses[index]->GetFieldValue("type");
            outputStream << "    " << type << "::DeSerializeBinary(inputStream__cdg, localFormat, remoteFormat);" << std::endl;
        }
    }
    for (index = 0; index < Members.size(); index++) {
        if (Members[index]->GetFieldValue("is-data") == "true") {
            type = Members[index]->GetFieldValue("type");
            name = Members[index]->MemberName;
            if (Members[index]->GetFieldValue("is-size_t") == "true") {
                outputStream << "    cmnDataDeSerializeBinary_size_t" << "(this->" << name << ", inputStream__cdg, localFormat, remoteFormat);" << std::endl;
            } else {
                outputStream << "    cmnData<" << type << " >::DeSerializeBinary" << "(this->" << name << ", inputStream__cdg, localFormat, remoteFormat);" << std::endl;
            }
        }
    }
    outputStream << "}" << std::endl;



    outputStream << "void " << className << "::SerializeText(std::ostream & " << CMN_UNUSED_wrapped("outputStream__cdg")
                 << ", const char " << CMN_UNUSED_wrapped("delimiter__cdg") << ") const CISST_THROW(std::runtime_error) {" << std::endl;
    outputStream << SkipIfEmpty("    bool someData__cdg = false;\n");
    for (index = 0; index < BaseClasses.size(); index++) {
        if (BaseClasses[index]->GetFieldValue("is-data") == "true") {
            type = BaseClasses[index]->GetFieldValue("type");
            outputStream << "    if (someData__cdg) {" << std::endl
                         << "        outputStream__cdg << delimiter__cdg;" << std::endl
                         << "    }" << std::endl
                         << "    someData__cdg = true;" << std::endl
                         << "    " << type << "::SerializeText(outputStream__cdg, delimiter__cdg);" << std::endl;
        }
    }
    for (index = 0; index < Members.size(); index++) {
        if (Members[index]->GetFieldValue("is-data") == "true") {
            type = Members[index]->GetFieldValue("type");
            name = Members[index]->MemberName;
            outputStream << "    if (someData__cdg) {" << std::endl
                         << "        outputStream__cdg << delimiter__cdg;" << std::endl
                         << "    }" << std::endl
                         << "    someData__cdg = true;" << std::endl
                         << "    " << "cmnData<" << type << " >::SerializeText(this->" << name << ", outputStream__cdg, delimiter__cdg);" << std::endl;
        }
    }
    outputStream << "}" << std::endl;

    outputStream << "std::string " << className << "::SerializeDescription(const char " << CMN_UNUSED_wrapped("delimiter__cdg")
                 << ", const std::string & " << CMN_UNUSED_wrapped("userDescription__cdg") << ") const {" << std::endl;
    outputStream << SkipIfEmpty("    bool someData__cdg = false;\n");
    outputStream << SkipIfEmpty("    const std::string prefix__cdg = (userDescription__cdg == \"\") ? \"\" : (userDescription__cdg + \".\");\n");
    outputStream << "    std::stringstream description__cdg;" << std::endl;
    for (index = 0; index < BaseClasses.size(); index++) {
        if (BaseClasses[index]->GetFieldValue("is-data") == "true") {
            type = BaseClasses[index]->GetFieldValue("type");
            outputStream << "    if (someData__cdg) {" << std::endl
                         << "        description__cdg << delimiter__cdg;" << std::endl
                         << "    }" << std::endl
                         << "    someData__cdg = true;" << std::endl
                         << "    description__cdg << " << type << "::SerializeDescription(delimiter__cdg, userDescription__cdg);" << std::endl;
        }
    }
    for (index = 0; index < Members.size(); index++) {
        if (Members[index]->GetFieldValue("is-data") == "true") {
            type = Members[index]->GetFieldValue("type");
            name = Members[index]->MemberName;
            outputStream << "    if (someData__cdg) {" << std::endl
                         << "        description__cdg << delimiter__cdg;" << std::endl
                         << "    }" << std::endl
                         << "    someData__cdg = true;" << std::endl
                         << "    description__cdg << cmnData<" << type << " >::SerializeDescription(this->" << name << ", delimiter__cdg, prefix__cdg + \""
                         << Members[index]->GetFieldValue("name") << "\");" << std::endl;
        }
    }
    outputStream << "    return description__cdg.str();" << std::endl
                 << "}" << std::endl;

    outputStream << "void " << className << "::DeSerializeText(std::istream & " << CMN_UNUSED_wrapped("inputStream__cdg") << "," << std::endl
                 << "                                          const char " << CMN_UNUSED_wrapped("delimiter__cdg") << ") CISST_THROW(std::runtime_error) {"<< std::endl;
    outputStream << SkipIfEmpty("    bool someData__cdg = false;\n");
    for (index = 0; index < BaseClasses.size(); index++) {
        if (BaseClasses[index]->GetFieldValue("is-data") == "true") {
            type = BaseClasses[index]->GetFieldValue("type");
            outputStream << "    if (someData__cdg) {" << std::endl
                         << "        cmnDataDeSerializeTextDelimiter(inputStream__cdg, delimiter__cdg, \"" << className << "\");" << std::endl
                         << "    }" << std::endl
                         << "    someData__cdg = true;" << std::endl
                         << "    " << type << "::DeSerializeText(inputStream__cdg, delimiter__cdg);" << std::endl;
        }
    }
    for (index = 0; index < Members.size(); index++) {
        if (Members[index]->GetFieldValue("is-data") == "true") {
            type = Members[index]->GetFieldValue("type");
            name = Members[index]->MemberName;
            outputStream << "    if (someData__cdg) {" << std::endl
                         << "        cmnDataDeSerializeTextDelimiter(inputStream__cdg, delimiter__cdg, \"" << className << "\");" << std::endl
                         << "    }" << std::endl
                         << "    someData__cdg = true;" << std::endl
                         << "    cmnData<" << type << " >::DeSerializeText(this->" << name << ", inputStream__cdg, delimiter__cdg);" << std::endl;
        }
    }
    outputStream << "}" << std::endl;


    if (this->GetFieldValue("generate-human-readable") == "true") {
        outputStream << "std::string " << className << "::HumanReadable(void) const {" << std::endl
                     << "    std::stringstream description__cdg;" << std::endl
                     << "    description__cdg << \"" << className << "\" << std::endl;" << std::endl;
        for (index = 0; index < BaseClasses.size(); index++) {
            if (BaseClasses[index]->GetFieldValue("is-data") == "true") {
                type = BaseClasses[index]->GetFieldValue("type");
                outputStream << "    description__cdg << cmnData< " << type << " >::HumanReadable(*this) << std::endl;" << std::endl;
            }
        }
        for (index = 0; index < Members.size(); index++) {
            if (Members[index]->GetFieldValue("is-data") == "true") {
                type = Members[index]->GetFieldValue("type");
                outputStream << "    description__cdg << \"  " << Members[index]->GetFieldValue("name")
                             << ":\" << cmnData<" << type << " >::HumanReadable(this->"
                             << Members[index]->MemberName << ");" << std::endl;
            }
        }
        outputStream << "    return description__cdg.str();" << std::endl
                     << "}" << std::endl;
    }

    outputStream << "template <>" << std::endl
                 << "void cmnDataJSON<" << className << " , void>::SerializeText(const " << className << " & data, Json::Value & jsonValue) {" << std::endl
                 << "    data.SerializeTextJSON(jsonValue);" << std::endl
                 << "}" << std::endl
                 << "void " << className << "::SerializeTextJSON(Json::Value & " << CMN_UNUSED_wrapped("jsonValue") << ") const {" << std::endl;
    for (index = 0; index < BaseClasses.size(); index++) {
        if (BaseClasses[index]->GetFieldValue("is-data") == "true") {
            type = BaseClasses[index]->GetFieldValue("type");
            outputStream << "    cmnDataJSON<" << type << " >::SerializeText(*(dynamic_cast<const " << type << "*>(this)), jsonValue);" << std::endl;
        }
    }
    for (index = 0; index < Members.size(); index++) {
        if (Members[index]->GetFieldValue("is-data") == "true") {
            type = Members[index]->GetFieldValue("type");
            name = Members[index]->MemberName;
            outputStream << "    cmnDataJSON<" << type << " >::SerializeText(this->" << name << ", jsonValue[\""
                         << Members[index]->GetFieldValue("name") << "\"]);" << std::endl;
        }
    }
    outputStream << "}" << std::endl
                 << "template<>" << std::endl
                 << "void cmnDataJSON<" << className << ",  void>::DeSerializeText(" << className << " & data, const Json::Value & jsonValue) CISST_THROW(std::runtime_error) {" << std::endl
                 << "    data.DeSerializeTextJSON(jsonValue);" << std::endl
                 << "}" << std::endl
                 << "void " << className << "::DeSerializeTextJSON(const Json::Value & " << CMN_UNUSED_wrapped("jsonValue") << ") CISST_THROW(std::runtime_error) {" << std::endl;
    for (index = 0; index < BaseClasses.size(); index++) {
        if (BaseClasses[index]->GetFieldValue("is-data") == "true") {
            type = BaseClasses[index]->GetFieldValue("type");
            outputStream << "    cmnDataJSON<" << type << " >::DeSerializeText(*(dynamic_cast<" << type << "*>(this)), jsonValue);" << std::endl;
        }
    }
    outputStream << "    Json::Value field__cdg;" << std::endl;
    for (index = 0; index < Members.size(); index++) {
        if (Members[index]->GetFieldValue("is-data") == "true") {
            type = Members[index]->GetFieldValue("type");
            name = Members[index]->MemberName;
            outputStream << "    field__cdg = jsonValue[\""
                         << Members[index]->GetFieldValue("name") << "\"];" << std::endl
                         << "    if (!field__cdg.empty()) {" << std::endl
                         << "        try {" << std::endl
                         << "            cmnDataJSON<" << type << " >::DeSerializeText(this->" << name << ", field__cdg);" << std::endl
                         << "        } catch (std::exception & e) {" << std::endl
                         << "            cmnThrow(std::string(e.what()) + \" < " << name << "\");" << std::endl
                         << "        }" << std::endl;
            // if there is no default value, we need one from JSON
            if (Members[index]->GetFieldValue("default").empty()) {
                outputStream << "    } else {" << std::endl
                             << "        cmnThrow(\"cmnDataJson<" << type << ">::DeSerializeText: empty JSON value for: " << name << "\");" << std::endl;
            }
            outputStream << "    };" << std::endl;
        }
    }
    outputStream << "}" << std::endl;

    for (index = 0; index < Enums.size(); ++index) {
        Enums[index]->GenerateDataFunctionsCode(outputStream);
    }
}


std::string cdgClass::ClassWithNamespace(void) const
{
    if (this->GetFieldValue("namespace") != "") {
        return this->GetFieldValue("namespace") + "::" + this->GetFieldValue("name");
    } else {
        return this->GetFieldValue("name");
    }
}


std::string cdgClass::SkipIfEmpty(const std::string & code) const
{
    if ((BaseClasses.size() > 0) || (Members.size() > 0)) {
        return code;
    }
    return "";
}


std::string cdgClass::CMN_UNUSED_wrapped(const std::string & parameter) const
{
    if ((BaseClasses.size() > 0) || (Members.size() > 0)) {
        return parameter;
    }
    return "CMN_UNUSED(" + parameter + ")";
}


void cdgClass::GeneratePython(std::ostream & outputStream) const
{
    const std::string name = this->GetFieldValue("name");
    const std::string fullName = this->ClassWithNamespace();
    outputStream << "    {" << std::endl
                 << "        pybind11::class_<" << fullName;
    for (size_t index = 0; index < BaseClasses.size(); index++) {
        outputStream << ", " << BaseClasses[index]->GetFieldValue("type");
    }
    outputStream << "> cls(m, \"" << name << "\");" << std::endl
                 << "        cls.def(pybind11::init<>());" << std::endl
                 << "        cls.def(\"__copy__\", [](const " << fullName << " & self) { return " << fullName << "(self); });" << std::endl;
    if (this->GetFieldValue("generate-human-readable") == "true") {
        outputStream << "        cls.def(\"__repr__\", [](const " << fullName << " & self) { return self.HumanReadable(); });" << std::endl;
    }
    for (size_t index = 0; index < Enums.size(); index++) {
        Enums[index]->GeneratePython(outputStream);
    }
    for (size_t index = 0; index < Members.size(); index++) {
        Members[index]->GeneratePython(outputStream);
    }
    outputStream << "    }" << std::endl;
}
