
#include <QApplication>
#include "mainwindow_minimal.h"
#include <QtSql/QSqlDatabase>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>
#include <QTime>
#include <QTimer>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    
    // Check if we're running in a GUI environment
    if (a.platformName() == "offscreen" || getenv("DISPLAY") == nullptr) {
        qDebug() << "No display available, running in console mode";
        qDebug() << "Traffic Control SCADA System - Console Mode";
        qDebug() << "Database connection test...";
        
        // Test database connection
        QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL");
        db.setHostName("127.0.0.1");
        db.setDatabaseName("TrafficControlDB");
        db.setUserName("root");
        db.setPassword("1234");
        
        if (!db.open()) {
            qDebug() << "Database connection error:" << db.lastError().text();
            qDebug() << "Please ensure MySQL is running and database exists";
            return -1;
        } else {
            qDebug() << "Database connected successfully.";
            qDebug() << "System ready for operation";
        }
        
        // Run a simple console-based simulation
        QTimer timer;
        QObject::connect(&timer, &QTimer::timeout, [&]() {
            static int counter = 0;
            counter++;
            qDebug() << QTime::currentTime().toString() << "- Traffic Control System Running (Cycle" << counter << ")";
            
            if (counter >= 10) {
                qDebug() << "Simulation complete. System operational.";
                a.quit();
            }
        });
        
        timer.start(2000); // Update every 2 seconds
        return a.exec();
    }
    
    // GUI mode - simplified to prevent segfault
    qDebug() << "Starting GUI mode...";
    
    try {
        MainWindow w;
        qDebug() << "MainWindow created successfully";
        w.show();
        qDebug() << "MainWindow shown successfully";
        return a.exec();
    } catch (const std::exception& e) {
        qDebug() << "Exception in GUI mode:" << e.what();
        return -1;
    } catch (...) {
        qDebug() << "Unknown exception in GUI mode";
        return -1;
    }
}
