// SPDX-License-Identifier: MIT OR LicenseRef-CISST

#include <cisstCommon/cmnLogger.h>

#ifdef TEST_QT
#include <QApplication>
#include <QWidget>
#include <EigenQt/VectorView>
#include <array>
#if CISST_HAS_QTNODES
#include <cisstMultiTask/mtsComponentModelQtNodes.h>
#include <QtNodes/DataFlowGraphModel>
#include <QtNodes/NodeDelegateModelRegistry>
#endif
#endif

int main(int argc, char ** argv)
{
    cmnLogger::SetMask(CMN_LOG_ALLOW_ALL);
#ifdef TEST_QT
    QApplication application(argc, argv);
    QWidget widget;
    EigenQt::VectorView values;
    values.setValue(std::array<double, 2>{1.0, 2.0});
#if CISST_HAS_QTNODES
    auto registry = std::make_shared<QtNodes::NodeDelegateModelRegistry>();
    QtNodes::DataFlowGraphModel graph(registry);
    mtsComponentModelQtNodes component("consumer", "component");
    if (component.name() != QStringLiteral("consumer")) {
        return 1;
    }
#endif
#else
    (void)argc;
    (void)argv;
#endif
    return 0;
}
