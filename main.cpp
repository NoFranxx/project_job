#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "patient.h"
#include "complaint.h"
#include "patientlistmodel.h"
#include "apiclient.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    // Регистрация типов для QML
    qmlRegisterType<Patient>("project_job", 1, 0, "Patient");
    qmlRegisterType<Complaint>("project_job", 1, 0, "Complaint");
    qmlRegisterType<PatientListModel>("project_job", 1, 0, "PatientListModel");
    qmlRegisterType<ApiClient>("project_job", 1, 0, "ApiClient");

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("project_job", "Main");

    return app.exec();
}
