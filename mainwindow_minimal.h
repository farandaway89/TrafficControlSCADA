#ifndef MAINWINDOW_MINIMAL_H
#define MAINWINDOW_MINIMAL_H

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QWidget>
#include <QGroupBox>
#include <QTimer>
#include <QTime>
#include <QTextEdit>
#include <QTabWidget>
#include <QStatusBar>
#include <QProgressBar>
#include <QScrollBar>
#include <QComboBox>
#include <QSpinBox>
#include <QCheckBox>
#include <QTableWidget>
#include <QHeaderView>
#include <QGroupBox>
#include <QSlider>
#include <QDateTime>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QRandomGenerator>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onButtonClicked();
    void onEmergencyClicked();
    void onAutoModeClicked();
    void updateTrafficLights();
    void onRefreshClicked();
    void onSettingsClicked();
    void onManualControl();
    void onIntersectionControl(int intersectionId, const QString &direction);
    void onUpdateSettings();
    void onShowAlerts();
    void updateTrafficData();
    void updateCharts();

private:
    void setupTrafficLights();
    void setupLoggingSystem();
    void setupStatusBar();
    void setupControlPanel();
    void setupSettingsPanel();
    void setupAnalyticsPanel();
    void updateLightDisplay(int intersection, const QString &direction, const QString &color);
    void updateLightDisplayWithAnimation(int intersection, const QString &direction, const QString &color);
    void addLogMessage(const QString &message);
    void updateSystemStatus();
    void addAlert(const QString &type, const QString &location, const QString &message);
    void loadIntersections();
    void updateIntersectionDisplay(int intersectionId);
    void createTrafficLightWidget(int intersectionId, const QString &name, const QString &location);
    void applyModernStyle();
    void updateDashboardInfo();
    void initializeDatabase();
    void loadTrafficLightsFromDatabase();
    
    QWidget *centralWidget;
    QVBoxLayout *mainLayout;
    QHBoxLayout *controlLayout;
    QGridLayout *trafficLayout;
    
    QTabWidget *mainTabWidget;
    QWidget *dashboardTab;
    QWidget *controlTab;
    QWidget *analyticsTab;
    QWidget *logTab;
    QWidget *settingsTab;
    
    QLabel *titleLabel;
    QPushButton *testButton;
    QPushButton *emergencyButton;
    QPushButton *autoModeButton;
    QPushButton *manualButton;
    QPushButton *refreshButton;
    QPushButton *settingsButton;
    
    // Control panel widgets
    QList<QGroupBox*> intersectionControlWidgets;
    QList<QPushButton*> intersectionButtons;
    
    // Settings widgets
    QComboBox *intersectionCombo;
    QSpinBox *greenDurationSpin;
    QSpinBox *redDurationSpin;
    QSpinBox *yellowDurationSpin;
    QPushButton *updateSettingsBtn;
    QCheckBox *autoModeCheckBox;
    QCheckBox *soundAlertsCheckBox;
    QCheckBox *emailAlertsCheckBox;
    
    // Analytics widgets
    QTextEdit *analyticsText;
    QTableWidget *trafficDataTable;
    QTableWidget *alertsTable;
    
    // Dashboard widgets
    QLabel *systemStatusLabel;
    QLabel *currentTimeLabel;
    QLabel *trafficFlowLabel;
    QLabel *efficiencyLabel;
    QProgressBar *trafficFlowBar;
    QProgressBar *efficiencyBar;
    QGroupBox *systemInfoGroup;
    QGroupBox *trafficStatsGroup;
    
    // Traffic light displays
    QGroupBox *intersection1Group;
    QGroupBox *intersection2Group;
    QGroupBox *intersection3Group;
    
    QLabel *intersection1North;
    QLabel *intersection1South;
    QLabel *intersection1East;
    QLabel *intersection1West;
    
    QLabel *intersection2North;
    QLabel *intersection2South;
    QLabel *intersection2East;
    QLabel *intersection2West;
    
    QLabel *intersection3North;
    QLabel *intersection3South;
    QLabel *intersection3East;
    QLabel *intersection3West;
    
    QTimer *updateTimer;
    bool emergencyMode;
    bool autoMode;
    int currentCycle;
    
    // Logging system
    QTextEdit *systemLog;
    QLabel *statusLabel;
    QProgressBar *systemHealthBar;
    QStatusBar *statusBar;
    
    // System status
    int systemHealth;
    int totalOperations;
    QDateTime lastUpdate;
    
    // Traffic data
    QMap<int, QMap<QString, QString>> intersectionStates;
    QMap<int, int> trafficVolumes;
    QMap<int, double> efficiencyScores;
    QMap<int, QList<int>> trafficHistory; // AI 이상탐지용 최근 교통량 이력
    
    // Current state
    bool manualModeActive;
    int currentIntersection;
    QDateTime lastDataUpdate;
};

#endif // MAINWINDOW_MINIMAL_H