#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTextEdit>
#include <QGroupBox>
#include <QProgressBar>
#include <QComboBox>
#include <QSpinBox>
#include <QTabWidget>
#include <QTableWidget>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QScrollArea>
#include <QFrame>
#include <QSlider>
#include <QCheckBox>
#include <QDateTime>
#include <QMenuBar>
#include <QStatusBar>
#include <QSystemTrayIcon>
#include <QAction>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void updateTrafficLights();
    void emergencyMode();
    void manualControl();
    void autoMode();
    void updateSettings();
    void showIntersectionDetails(int intersectionId);
    void toggleTrafficLight(int intersectionId, const QString &direction);
    void updateTrafficData();
    void showAlerts();
    void showSettings();

private:
    void setupUI();
    void setupMenuBar();
    void setupStatusBar();
    void setupDashboardTab();
    void setupControlTab();
    void setupAnalyticsTab();
    void setupSettingsTab();
    void loadIntersections();
    void updateIntersectionDisplay(int intersectionId);
    void logControlAction(int intersectionId, const QString &action, const QString &oldState, const QString &newState);
    void updateCharts();
    void createTrafficLightWidget(int intersectionId, const QString &name, const QString &location);
    void applyModernStyle();
    void addAlert(const QString &type, const QString &location, const QString &message);
    void loadAlertsFromDatabase();
    void updateTrafficDataFromDatabase();
    
    QTimer *updateTimer;
    QTimer *dataUpdateTimer;
    QSqlDatabase db;
    
    // Main UI Components
    QWidget *centralWidget;
    QTabWidget *mainTabWidget;
    QVBoxLayout *mainLayout;
    
    // Dashboard Tab
    QWidget *dashboardTab;
    QScrollArea *dashboardScrollArea;
    QWidget *dashboardContent;
    QGridLayout *dashboardLayout;
    
    // Intersection Control Tab
    QWidget *controlTab;
    QGridLayout *controlLayout;
    
    // Analytics Tab
    QWidget *analyticsTab;
    QVBoxLayout *analyticsLayout;
    QTextEdit *analyticsText;
    
    // Settings Tab
    QWidget *settingsTab;
    QVBoxLayout *settingsLayout;
    
    // System Status Widget
    QGroupBox *systemStatusGroup;
    QProgressBar *systemStatusBar;
    QLabel *connectionStatusLabel;
    QLabel *lastUpdateLabel;
    
    // Intersection widgets (dynamic)
    QList<QGroupBox*> intersectionWidgets;
    QList<QLabel*> trafficLightLabels;
    
    // Control buttons
    QPushButton *emergencyBtn;
    QPushButton *manualBtn;
    QPushButton *autoBtn;
    QPushButton *refreshBtn;
    
    // Status display
    QTextEdit *statusLog;
    QTableWidget *alertsTable;
    
    // Settings
    QComboBox *intersectionCombo;
    QSpinBox *greenDurationSpin;
    QSpinBox *redDurationSpin;
    QSpinBox *yellowDurationSpin;
    QPushButton *updateSettingsBtn;
    QCheckBox *autoModeCheckBox;
    QCheckBox *soundAlertsCheckBox;
    
    // Menu and Status
    QMenuBar *menuBar;
    QStatusBar *statusBar;
    QSystemTrayIcon *trayIcon;
    
    // Current state
    bool emergencyModeActive;
    bool autoModeActive;
    int currentIntersection;
    QDateTime lastDataUpdate;
    
    // Data storage
    QMap<int, QMap<QString, QString>> intersectionStates;
    QMap<int, int> trafficVolumes;
};

#endif // MAINWINDOW_H