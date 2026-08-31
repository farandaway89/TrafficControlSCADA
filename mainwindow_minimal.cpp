#include "mainwindow_minimal.h"
#include <QMessageBox>
#include <QGroupBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QTime>
#include <QApplication>
#include <QThread>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <cmath>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), emergencyMode(false), autoMode(true), currentCycle(0), 
      systemHealth(100), totalOperations(0), manualModeActive(false), currentIntersection(1)
{
    setWindowTitle("🚦 Traffic Control SCADA System v2.0");
    setMinimumSize(1400, 900);
    resize(1600, 1000);
    
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    mainLayout = new QVBoxLayout(centralWidget);
    
    // Create main tab widget
    mainTabWidget = new QTabWidget(this);
    mainLayout->addWidget(mainTabWidget);
    
    // Create tabs
    dashboardTab = new QWidget();
    controlTab = new QWidget();
    analyticsTab = new QWidget();
    logTab = new QWidget();
    settingsTab = new QWidget();
    
    mainTabWidget->addTab(dashboardTab, "📊 Dashboard");
    mainTabWidget->addTab(controlTab, "🎛️ Control");
    mainTabWidget->addTab(analyticsTab, "📈 Analytics");
    mainTabWidget->addTab(logTab, "📝 System Log");
    mainTabWidget->addTab(settingsTab, "⚙️ Settings");
    
    // Setup dashboard tab
    QVBoxLayout *dashboardLayout = new QVBoxLayout(dashboardTab);
    
    // Title with enhanced styling
    titleLabel = new QLabel("🚦 Intelligent Traffic Control SCADA System", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("QLabel { font-size: 24px; font-weight: bold; color: #2196F3; margin: 15px; padding: 15px; background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #E3F2FD, stop:1 #BBDEFB); border-radius: 10px; border: 2px solid #2196F3; }");
    
    // Enhanced Dashboard Info Panel
    QGroupBox *dashboardInfoGroup = new QGroupBox("📊 System Overview", this);
    dashboardInfoGroup->setStyleSheet("QGroupBox { font-weight: bold; font-size: 16px; color: #1976D2; border: 2px solid #2196F3; border-radius: 10px; margin: 10px; padding-top: 15px; background-color: #F5F5F5; } QGroupBox::title { subcontrol-origin: margin; left: 15px; padding: 0 10px 0 10px; background-color: white; }");
    QGridLayout *dashboardInfoLayout = new QGridLayout(dashboardInfoGroup);
    
    // System Status
    systemStatusLabel = new QLabel("🟢 System Online", this);
    systemStatusLabel->setStyleSheet("QLabel { font-size: 16px; font-weight: bold; color: #4CAF50; padding: 8px; background-color: #E8F5E8; border-radius: 5px; }");
    
    // Current Time
    currentTimeLabel = new QLabel("🕐 " + QTime::currentTime().toString("hh:mm:ss"), this);
    currentTimeLabel->setStyleSheet("QLabel { font-size: 14px; color: #666; padding: 8px; background-color: #F0F0F0; border-radius: 5px; }");
    
    // Traffic Flow Status
    trafficFlowLabel = new QLabel("🚗 Traffic Flow: Normal", this);
    trafficFlowLabel->setStyleSheet("QLabel { font-size: 14px; color: #2196F3; padding: 8px; background-color: #E3F2FD; border-radius: 5px; }");
    trafficFlowBar = new QProgressBar(this);
    trafficFlowBar->setRange(0, 100);
    trafficFlowBar->setValue(75);
    trafficFlowBar->setStyleSheet("QProgressBar { border: 2px solid #2196F3; border-radius: 8px; text-align: center; font-weight: bold; height: 25px; } QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #4CAF50, stop:1 #8BC34A); border-radius: 6px; }");
    
    // System Efficiency
    efficiencyLabel = new QLabel("⚡ Efficiency: 85%", this);
    efficiencyLabel->setStyleSheet("QLabel { font-size: 14px; color: #FF9800; padding: 8px; background-color: #FFF3E0; border-radius: 5px; }");
    efficiencyBar = new QProgressBar(this);
    efficiencyBar->setRange(0, 100);
    efficiencyBar->setValue(85);
    efficiencyBar->setStyleSheet("QProgressBar { border: 2px solid #FF9800; border-radius: 8px; text-align: center; font-weight: bold; height: 25px; } QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #FFC107, stop:1 #FFEB3B); border-radius: 6px; }");
    
    // Layout for dashboard info
    dashboardInfoLayout->addWidget(systemStatusLabel, 0, 0);
    dashboardInfoLayout->addWidget(currentTimeLabel, 0, 1);
    dashboardInfoLayout->addWidget(trafficFlowLabel, 1, 0);
    dashboardInfoLayout->addWidget(trafficFlowBar, 1, 1);
    dashboardInfoLayout->addWidget(efficiencyLabel, 2, 0);
    dashboardInfoLayout->addWidget(efficiencyBar, 2, 1);
    
    // Control buttons with enhanced styling and hover effects
    controlLayout = new QHBoxLayout();
    testButton = new QPushButton("🔧 Test System", this);
    emergencyButton = new QPushButton("🚨 Emergency Mode", this);
    autoModeButton = new QPushButton("🤖 Auto Mode", this);
    manualButton = new QPushButton("✋ Manual Mode", this);
    refreshButton = new QPushButton("🔄 Refresh", this);
    settingsButton = new QPushButton("⚙️ Settings", this);
    
    // Enhanced button styling with hover and press effects
    QString baseButtonStyle = "QPushButton { font-size: 14px; font-weight: bold; padding: 12px 20px; border-radius: 8px; margin: 5px; border: 2px solid; min-width: 120px; } QPushButton:hover { background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 rgba(255,255,255,0.2), stop:1 rgba(255,255,255,0.1)); border-width: 3px; } QPushButton:pressed { background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 rgba(0,0,0,0.1), stop:1 rgba(0,0,0,0.2)); }";
    
    testButton->setStyleSheet(baseButtonStyle + "QPushButton { background-color: #607D8B; color: white; border-color: #455A64; }");
    emergencyButton->setStyleSheet(baseButtonStyle + "QPushButton { background-color: #f44336; color: white; border-color: #d32f2f; }");
    autoModeButton->setStyleSheet(baseButtonStyle + "QPushButton { background-color: #2196F3; color: white; border-color: #1976D2; }");
    manualButton->setStyleSheet(baseButtonStyle + "QPushButton { background-color: #FF9800; color: white; border-color: #F57C00; }");
    refreshButton->setStyleSheet(baseButtonStyle + "QPushButton { background-color: #4CAF50; color: white; border-color: #388E3C; }");
    settingsButton->setStyleSheet(baseButtonStyle + "QPushButton { background-color: #9C27B0; color: white; border-color: #7B1FA2; }");
    
    controlLayout->addWidget(testButton);
    controlLayout->addWidget(emergencyButton);
    controlLayout->addWidget(autoModeButton);
    controlLayout->addWidget(manualButton);
    controlLayout->addWidget(refreshButton);
    controlLayout->addWidget(settingsButton);
    
    // Setup traffic lights
    setupTrafficLights();
    
    // Add to dashboard layout
    dashboardLayout->addWidget(titleLabel);
    dashboardLayout->addWidget(dashboardInfoGroup);
    dashboardLayout->addLayout(controlLayout);
    dashboardLayout->addLayout(trafficLayout);
    
    // Setup all panels
    setupLoggingSystem();
    setupControlPanel();
    setupSettingsPanel();
    setupAnalyticsPanel();
    setupStatusBar();
    
    // Load initial data
    loadIntersections();
    
    // Connect signals
    connect(testButton, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(emergencyButton, &QPushButton::clicked, this, &MainWindow::onEmergencyClicked);
    connect(autoModeButton, &QPushButton::clicked, this, &MainWindow::onAutoModeClicked);
    connect(manualButton, &QPushButton::clicked, this, &MainWindow::onManualControl);
    connect(refreshButton, &QPushButton::clicked, this, &MainWindow::onRefreshClicked);
    connect(settingsButton, &QPushButton::clicked, this, &MainWindow::onSettingsClicked);
    
    // Setup timer for auto mode
    updateTimer = new QTimer(this);
    connect(updateTimer, &QTimer::timeout, this, &MainWindow::updateTrafficLights);
    updateTimer->start(2000); // Update every 2 seconds
    
    // Setup data update timer
    QTimer *dataTimer = new QTimer(this);
    connect(dataTimer, &QTimer::timeout, this, &MainWindow::updateTrafficData);
    dataTimer->start(5000); // Update data every 5 seconds
    
    // Setup dashboard update timer
    QTimer *dashboardTimer = new QTimer(this);
    connect(dashboardTimer, &QTimer::timeout, this, &MainWindow::updateDashboardInfo);
    dashboardTimer->start(1000); // Update dashboard every 1 second
    
    // Initialize database connection
    initializeDatabase();
    
    // Initial log message
    addLogMessage("🚦 Traffic Control SCADA System Started");
    addLogMessage("✅ All systems operational");
    updateSystemStatus();
}

MainWindow::~MainWindow()
{
    if (updateTimer) {
        updateTimer->stop();
    }
}

void MainWindow::setupTrafficLights()
{
    trafficLayout = new QGridLayout();
    
    // Intersection 1
    intersection1Group = new QGroupBox("Intersection 1 - Main St & 1st Ave", this);
    QGridLayout *layout1 = new QGridLayout(intersection1Group);
    
    intersection1North = new QLabel("🔴", this);
    intersection1South = new QLabel("🔴", this);
    intersection1East = new QLabel("🟢", this);
    intersection1West = new QLabel("🟢", this);
    
    intersection1North->setAlignment(Qt::AlignCenter);
    intersection1South->setAlignment(Qt::AlignCenter);
    intersection1East->setAlignment(Qt::AlignCenter);
    intersection1West->setAlignment(Qt::AlignCenter);
    
    intersection1North->setStyleSheet("QLabel { font-size: 24px; padding: 10px; background-color: #F5F5F5; border: 2px solid #ddd; border-radius: 50%; min-width: 45px; min-height: 45px; }");
    intersection1South->setStyleSheet("QLabel { font-size: 24px; padding: 10px; background-color: #F5F5F5; border: 2px solid #ddd; border-radius: 50%; min-width: 45px; min-height: 45px; }");
    intersection1East->setStyleSheet("QLabel { font-size: 24px; padding: 10px; background-color: #F5F5F5; border: 2px solid #ddd; border-radius: 50%; min-width: 45px; min-height: 45px; }");
    intersection1West->setStyleSheet("QLabel { font-size: 24px; padding: 10px; background-color: #F5F5F5; border: 2px solid #ddd; border-radius: 50%; min-width: 45px; min-height: 45px; }");
    
    layout1->addWidget(new QLabel("North"), 0, 1);
    layout1->addWidget(intersection1North, 1, 1);
    layout1->addWidget(new QLabel("West"), 1, 0);
    layout1->addWidget(intersection1West, 1, 0);
    layout1->addWidget(new QLabel("East"), 1, 2);
    layout1->addWidget(intersection1East, 1, 2);
    layout1->addWidget(new QLabel("South"), 2, 1);
    layout1->addWidget(intersection1South, 2, 1);
    
    // Intersection 2
    intersection2Group = new QGroupBox("Intersection 2 - Main St & 2nd Ave", this);
    QGridLayout *layout2 = new QGridLayout(intersection2Group);
    
    intersection2North = new QLabel("🔴", this);
    intersection2South = new QLabel("🔴", this);
    intersection2East = new QLabel("🔴", this);
    intersection2West = new QLabel("🔴", this);
    
    intersection2North->setAlignment(Qt::AlignCenter);
    intersection2South->setAlignment(Qt::AlignCenter);
    intersection2East->setAlignment(Qt::AlignCenter);
    intersection2West->setAlignment(Qt::AlignCenter);
    
    intersection2North->setStyleSheet("QLabel { font-size: 24px; padding: 10px; background-color: #F5F5F5; border: 2px solid #ddd; border-radius: 50%; min-width: 45px; min-height: 45px; }");
    intersection2South->setStyleSheet("QLabel { font-size: 24px; padding: 10px; background-color: #F5F5F5; border: 2px solid #ddd; border-radius: 50%; min-width: 45px; min-height: 45px; }");
    intersection2East->setStyleSheet("QLabel { font-size: 24px; padding: 10px; background-color: #F5F5F5; border: 2px solid #ddd; border-radius: 50%; min-width: 45px; min-height: 45px; }");
    intersection2West->setStyleSheet("QLabel { font-size: 24px; padding: 10px; background-color: #F5F5F5; border: 2px solid #ddd; border-radius: 50%; min-width: 45px; min-height: 45px; }");
    
    layout2->addWidget(new QLabel("North"), 0, 1);
    layout2->addWidget(intersection2North, 1, 1);
    layout2->addWidget(new QLabel("West"), 1, 0);
    layout2->addWidget(intersection2West, 1, 0);
    layout2->addWidget(new QLabel("East"), 1, 2);
    layout2->addWidget(intersection2East, 1, 2);
    layout2->addWidget(new QLabel("South"), 2, 1);
    layout2->addWidget(intersection2South, 2, 1);
    
    // Intersection 3
    intersection3Group = new QGroupBox("Intersection 3 - Main St & 3rd Ave", this);
    QGridLayout *layout3 = new QGridLayout(intersection3Group);
    
    intersection3North = new QLabel("🔴", this);
    intersection3South = new QLabel("🔴", this);
    intersection3East = new QLabel("🔴", this);
    intersection3West = new QLabel("🔴", this);
    
    intersection3North->setAlignment(Qt::AlignCenter);
    intersection3South->setAlignment(Qt::AlignCenter);
    intersection3East->setAlignment(Qt::AlignCenter);
    intersection3West->setAlignment(Qt::AlignCenter);
    
    intersection3North->setStyleSheet("QLabel { font-size: 24px; padding: 10px; background-color: #F5F5F5; border: 2px solid #ddd; border-radius: 50%; min-width: 45px; min-height: 45px; }");
    intersection3South->setStyleSheet("QLabel { font-size: 24px; padding: 10px; background-color: #F5F5F5; border: 2px solid #ddd; border-radius: 50%; min-width: 45px; min-height: 45px; }");
    intersection3East->setStyleSheet("QLabel { font-size: 24px; padding: 10px; background-color: #F5F5F5; border: 2px solid #ddd; border-radius: 50%; min-width: 45px; min-height: 45px; }");
    intersection3West->setStyleSheet("QLabel { font-size: 24px; padding: 10px; background-color: #F5F5F5; border: 2px solid #ddd; border-radius: 50%; min-width: 45px; min-height: 45px; }");
    
    layout3->addWidget(new QLabel("North"), 0, 1);
    layout3->addWidget(intersection3North, 1, 1);
    layout3->addWidget(new QLabel("West"), 1, 0);
    layout3->addWidget(intersection3West, 1, 0);
    layout3->addWidget(new QLabel("East"), 1, 2);
    layout3->addWidget(intersection3East, 1, 2);
    layout3->addWidget(new QLabel("South"), 2, 1);
    layout3->addWidget(intersection3South, 2, 1);
    
    // Add to traffic layout
    trafficLayout->addWidget(intersection1Group, 0, 0);
    trafficLayout->addWidget(intersection2Group, 0, 1);
    trafficLayout->addWidget(intersection3Group, 0, 2);
}

void MainWindow::onButtonClicked()
{
    // Immediate visual feedback
    testButton->setText("🔧 Testing...");
    testButton->setStyleSheet("QPushButton { background-color: #FFC107; color: black; font-size: 14px; padding: 12px 20px; border-radius: 8px; margin: 5px; border: 2px solid #FF8F00; font-weight: bold; }");
    testButton->repaint();
    QApplication::processEvents();
    
    // Simulate test delay
    QThread::msleep(500);
    
    QString status = QString("🚦 Traffic Control SCADA System is working!\n\n"
        "Current Status:\n"
        "• Emergency Mode: %1\n"
        "• Auto Mode: %2\n"
        "• Current Cycle: %3\n"
        "• System Health: %4%\n"
        "• Total Operations: %5\n\n"
        "System is operational and monitoring traffic intersections.")
        .arg(emergencyMode ? "ON" : "OFF")
        .arg(autoMode ? "ON" : "OFF")
        .arg(currentCycle)
        .arg(systemHealth)
        .arg(totalOperations);
    
    // Reset button appearance
    testButton->setText("🔧 Test System");
    testButton->setStyleSheet("QPushButton { background-color: #607D8B; color: white; font-size: 14px; padding: 12px 20px; border-radius: 8px; margin: 5px; border: 2px solid #455A64; font-weight: bold; } QPushButton:hover { background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 rgba(255,255,255,0.2), stop:1 rgba(255,255,255,0.1)); border-width: 3px; } QPushButton:pressed { background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 rgba(0,0,0,0.1), stop:1 rgba(0,0,0,0.2)); }");
    
    addLogMessage("🔧 System test completed successfully");
    QMessageBox::information(this, "System Test", status);
}

void MainWindow::onEmergencyClicked()
{
    // Immediate visual feedback
    if (!emergencyMode) {
        emergencyButton->setText("🚨 ACTIVATING...");
        emergencyButton->setStyleSheet("QPushButton { background-color: #FF5722; color: white; font-size: 14px; padding: 12px 20px; border-radius: 8px; margin: 5px; border: 3px solid #D32F2F; font-weight: bold; animation: blink 0.5s infinite; }");
        emergencyButton->repaint();
        QApplication::processEvents();
        QThread::msleep(300);
    }
    
    emergencyMode = !emergencyMode;
    if (emergencyMode) {
        emergencyButton->setText("🚨 EMERGENCY ON");
        emergencyButton->setStyleSheet("QPushButton { background-color: #ff5722; color: white; font-size: 14px; padding: 12px 20px; border-radius: 8px; margin: 5px; border: 3px solid #D32F2F; font-weight: bold; } QPushButton:hover { background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 rgba(255,255,255,0.2), stop:1 rgba(255,255,255,0.1)); }");
        
        addLogMessage("🚨 EMERGENCY MODE ACTIVATED");
        
        // Flash effect for emergency activation
        for (int i = 0; i < 3; i++) {
            systemStatusLabel->setText("🔴 EMERGENCY MODE");
            systemStatusLabel->setStyleSheet("QLabel { font-size: 16px; font-weight: bold; color: #f44336; padding: 8px; background-color: #FFEBEE; border-radius: 5px; }");
            systemStatusLabel->repaint();
            QApplication::processEvents();
            QThread::msleep(200);
            systemStatusLabel->setText("🟢 System Online");
            systemStatusLabel->setStyleSheet("QLabel { font-size: 16px; font-weight: bold; color: #4CAF50; padding: 8px; background-color: #E8F5E8; border-radius: 5px; }");
            systemStatusLabel->repaint();
            QApplication::processEvents();
            QThread::msleep(200);
        }
        
        // Set all lights to red with animation
        updateLightDisplay(1, "North", "RED");
        updateLightDisplay(1, "South", "RED");
        updateLightDisplay(1, "East", "RED");
        updateLightDisplay(1, "West", "RED");
        updateLightDisplay(2, "North", "RED");
        updateLightDisplay(2, "South", "RED");
        updateLightDisplay(2, "East", "RED");
        updateLightDisplay(2, "West", "RED");
        updateLightDisplay(3, "North", "RED");
        updateLightDisplay(3, "South", "RED");
        updateLightDisplay(3, "East", "RED");
        updateLightDisplay(3, "West", "RED");
        
        addLogMessage("🔴 All traffic lights set to RED");
        QMessageBox::warning(this, "Emergency Mode", "🚨 EMERGENCY MODE ACTIVATED\n\nAll traffic lights set to RED for emergency vehicle priority.");
    } else {
        emergencyButton->setText("🚨 Emergency Mode");
        emergencyButton->setStyleSheet("QPushButton { background-color: #f44336; color: white; font-size: 14px; padding: 12px 20px; border-radius: 8px; margin: 5px; border: 2px solid #d32f2f; font-weight: bold; } QPushButton:hover { background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 rgba(255,255,255,0.2), stop:1 rgba(255,255,255,0.1)); border-width: 3px; } QPushButton:pressed { background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 rgba(0,0,0,0.1), stop:1 rgba(0,0,0,0.2)); }");
        addLogMessage("✅ Emergency mode deactivated - returning to normal operation");
        QMessageBox::information(this, "Emergency Mode", "Emergency mode deactivated. Returning to normal operation.");
    }
    updateSystemStatus();
}

void MainWindow::onAutoModeClicked()
{
    // Immediate visual feedback
    if (!autoMode) {
        autoModeButton->setText("🤖 STARTING...");
        autoModeButton->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; font-size: 14px; padding: 12px 20px; border-radius: 8px; margin: 5px; border: 3px solid #388E3C; font-weight: bold; }");
        autoModeButton->repaint();
        QApplication::processEvents();
        QThread::msleep(200);
    }
    
    autoMode = !autoMode;
    if (autoMode) {
        autoModeButton->setText("🤖 AUTO ON");
        autoModeButton->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; font-size: 14px; padding: 12px 20px; border-radius: 8px; margin: 5px; border: 3px solid #388E3C; font-weight: bold; } QPushButton:hover { background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 rgba(255,255,255,0.2), stop:1 rgba(255,255,255,0.1)); }");
        addLogMessage("🤖 Auto mode activated - traffic lights cycling automatically");
        
        // Update efficiency display
        efficiencyLabel->setText("⚡ Efficiency: 92%");
        efficiencyBar->setValue(92);
        efficiencyBar->setStyleSheet("QProgressBar { border: 2px solid #FF9800; border-radius: 8px; text-align: center; font-weight: bold; height: 25px; } QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #4CAF50, stop:1 #8BC34A); border-radius: 6px; }");
        
        QMessageBox::information(this, "Auto Mode", "🤖 Auto mode activated. Traffic lights will cycle automatically.");
    } else {
        autoModeButton->setText("🤖 Auto Mode");
        autoModeButton->setStyleSheet("QPushButton { background-color: #2196F3; color: white; font-size: 14px; padding: 12px 20px; border-radius: 8px; margin: 5px; border: 2px solid #1976D2; font-weight: bold; } QPushButton:hover { background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 rgba(255,255,255,0.2), stop:1 rgba(255,255,255,0.1)); border-width: 3px; } QPushButton:pressed { background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 rgba(0,0,0,0.1), stop:1 rgba(0,0,0,0.2)); }");
        addLogMessage("⏸️ Auto mode deactivated - manual control enabled");
        
        // Update efficiency display
        efficiencyLabel->setText("⚡ Efficiency: 78%");
        efficiencyBar->setValue(78);
        efficiencyBar->setStyleSheet("QProgressBar { border: 2px solid #FF9800; border-radius: 8px; text-align: center; font-weight: bold; height: 25px; } QProgressBar::chunk { background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #FFC107, stop:1 #FFEB3B); border-radius: 6px; }");
        
        QMessageBox::information(this, "Auto Mode", "Auto mode deactivated. Manual control enabled.");
    }
    updateSystemStatus();
}

void MainWindow::updateTrafficLights()
{
    if (!autoMode || emergencyMode) return;
    
    currentCycle++;
    addLogMessage(QString("🔄 Traffic cycle update - Cycle %1").arg(currentCycle));
    
    // Cycle through different states
    if (currentCycle % 3 == 1) {
        // State 1: Intersection 1 East/West Green
        updateLightDisplay(1, "North", "RED");
        updateLightDisplay(1, "South", "RED");
        updateLightDisplay(1, "East", "GREEN");
        updateLightDisplay(1, "West", "GREEN");
        updateLightDisplay(2, "North", "RED");
        updateLightDisplay(2, "South", "RED");
        updateLightDisplay(2, "East", "RED");
        updateLightDisplay(2, "West", "RED");
        updateLightDisplay(3, "North", "RED");
        updateLightDisplay(3, "South", "RED");
        updateLightDisplay(3, "East", "RED");
        updateLightDisplay(3, "West", "RED");
    } else if (currentCycle % 3 == 2) {
        // State 2: Intersection 2 East/West Green
        updateLightDisplay(1, "North", "RED");
        updateLightDisplay(1, "South", "RED");
        updateLightDisplay(1, "East", "RED");
        updateLightDisplay(1, "West", "RED");
        updateLightDisplay(2, "North", "RED");
        updateLightDisplay(2, "South", "RED");
        updateLightDisplay(2, "East", "GREEN");
        updateLightDisplay(2, "West", "GREEN");
        updateLightDisplay(3, "North", "RED");
        updateLightDisplay(3, "South", "RED");
        updateLightDisplay(3, "East", "RED");
        updateLightDisplay(3, "West", "RED");
    } else {
        // State 3: Intersection 3 East/West Green
        updateLightDisplay(1, "North", "RED");
        updateLightDisplay(1, "South", "RED");
        updateLightDisplay(1, "East", "RED");
        updateLightDisplay(1, "West", "RED");
        updateLightDisplay(2, "North", "RED");
        updateLightDisplay(2, "South", "RED");
        updateLightDisplay(2, "East", "RED");
        updateLightDisplay(2, "West", "RED");
        updateLightDisplay(3, "North", "RED");
        updateLightDisplay(3, "South", "RED");
        updateLightDisplay(3, "East", "GREEN");
        updateLightDisplay(3, "West", "GREEN");
    }
}

void MainWindow::updateLightDisplay(int intersection, const QString &direction, const QString &color)
{
    QLabel *label = nullptr;
    
    if (intersection == 1) {
        if (direction == "North") label = intersection1North;
        else if (direction == "South") label = intersection1South;
        else if (direction == "East") label = intersection1East;
        else if (direction == "West") label = intersection1West;
    } else if (intersection == 2) {
        if (direction == "North") label = intersection2North;
        else if (direction == "South") label = intersection2South;
        else if (direction == "East") label = intersection2East;
        else if (direction == "West") label = intersection2West;
    } else if (intersection == 3) {
        if (direction == "North") label = intersection3North;
        else if (direction == "South") label = intersection3South;
        else if (direction == "East") label = intersection3East;
        else if (direction == "West") label = intersection3West;
    }
    
    if (label) {
        if (color == "GREEN") {
            label->setText("🟢");
        } else if (color == "YELLOW") {
            label->setText("🟡");
        } else {
            label->setText("🔴");
        }
    }
}

void MainWindow::updateLightDisplayWithAnimation(int intersection, const QString &direction, const QString &color)
{
    QLabel *label = nullptr;
    
    if (intersection == 1) {
        if (direction == "North") label = intersection1North;
        else if (direction == "South") label = intersection1South;
        else if (direction == "East") label = intersection1East;
        else if (direction == "West") label = intersection1West;
    } else if (intersection == 2) {
        if (direction == "North") label = intersection2North;
        else if (direction == "South") label = intersection2South;
        else if (direction == "East") label = intersection2East;
        else if (direction == "West") label = intersection2West;
    } else if (intersection == 3) {
        if (direction == "North") label = intersection3North;
        else if (direction == "South") label = intersection3South;
        else if (direction == "East") label = intersection3East;
        else if (direction == "West") label = intersection3West;
    }
    
    if (label) {
        // Animation effect - flash before changing
        QString originalText = label->text();
        QString originalStyle = label->styleSheet();
        
        // Flash effect
        for (int i = 0; i < 3; i++) {
            label->setText("⚡");
            label->setStyleSheet("QLabel { font-size: 24px; padding: 10px; background-color: #FFD700; border-radius: 50%; }");
            label->repaint();
            QApplication::processEvents();
            QThread::msleep(100);
            
            label->setText(originalText);
            label->setStyleSheet(originalStyle);
            label->repaint();
            QApplication::processEvents();
            QThread::msleep(100);
        }
        
        // Set final color with enhanced styling
        if (color == "GREEN") {
            label->setText("🟢");
            label->setStyleSheet("QLabel { font-size: 24px; padding: 10px; background-color: #E8F5E8; border: 3px solid #4CAF50; border-radius: 50%; min-width: 45px; min-height: 45px; }");
        } else if (color == "YELLOW") {
            label->setText("🟡");
            label->setStyleSheet("QLabel { font-size: 24px; padding: 10px; background-color: #FFF8E1; border: 3px solid #FF9800; border-radius: 50%; min-width: 45px; min-height: 45px; }");
        } else {
            label->setText("🔴");
            label->setStyleSheet("QLabel { font-size: 24px; padding: 10px; background-color: #FFEBEE; border: 3px solid #f44336; border-radius: 50%; min-width: 45px; min-height: 45px; }");
        }
        
        // Final pulse effect
        QTimer::singleShot(200, [label]() {
            if (label) {
                QString currentStyle = label->styleSheet();
                label->setStyleSheet(currentStyle + " QLabel { animation: pulse 0.5s ease-in-out; }");
                label->repaint();
                QApplication::processEvents();
            }
        });
    }
}

void MainWindow::setupLoggingSystem()
{
    QVBoxLayout *logLayout = new QVBoxLayout(logTab);
    
    QLabel *logTitle = new QLabel("📝 System Log", this);
    logTitle->setStyleSheet("QLabel { font-size: 16px; font-weight: bold; color: #2196F3; margin: 5px; }");
    
    systemLog = new QTextEdit(this);
    systemLog->setReadOnly(true);
    systemLog->setStyleSheet("QTextEdit { background-color: #f5f5f5; border: 1px solid #ddd; border-radius: 5px; font-family: 'Consolas', monospace; font-size: 12px; }");
    
    QPushButton *clearLogButton = new QPushButton("🗑️ Clear Log", this);
    clearLogButton->setStyleSheet("QPushButton { background-color: #f44336; color: white; font-size: 12px; padding: 5px; border-radius: 3px; }");
    connect(clearLogButton, &QPushButton::clicked, [this]() { systemLog->clear(); });
    
    logLayout->addWidget(logTitle);
    logLayout->addWidget(systemLog);
    logLayout->addWidget(clearLogButton);
}

void MainWindow::setupStatusBar()
{
    statusBar = new QStatusBar(this);
    setStatusBar(statusBar);
    
    statusLabel = new QLabel("System Ready", this);
    systemHealthBar = new QProgressBar(this);
    systemHealthBar->setRange(0, 100);
    systemHealthBar->setValue(100);
    systemHealthBar->setStyleSheet("QProgressBar { border: 2px solid grey; border-radius: 5px; text-align: center; } QProgressBar::chunk { background-color: #4CAF50; }");
    
    statusBar->addWidget(statusLabel);
    statusBar->addPermanentWidget(systemHealthBar);
}

void MainWindow::addLogMessage(const QString &message)
{
    if (systemLog) {
        QString timestamp = QTime::currentTime().toString("hh:mm:ss");
        systemLog->append(QString("[%1] %2").arg(timestamp).arg(message));
        systemLog->verticalScrollBar()->setValue(systemLog->verticalScrollBar()->maximum());
    }
}

void MainWindow::updateSystemStatus()
{
    lastUpdate = QDateTime::currentDateTime();
    totalOperations++;
    
    // Simulate system health changes
    if (emergencyMode) {
        systemHealth = qMax(50, systemHealth - 1);
    } else {
        systemHealth = qMin(100, systemHealth + 1);
    }
    
    if (statusLabel) {
        QString status = QString("Last Update: %1 | Operations: %2 | Health: %3%")
            .arg(lastUpdate.toString("hh:mm:ss"))
            .arg(totalOperations)
            .arg(systemHealth);
        statusLabel->setText(status);
    }
    
    if (systemHealthBar) {
        systemHealthBar->setValue(systemHealth);
        if (systemHealth < 30) {
            systemHealthBar->setStyleSheet("QProgressBar { border: 2px solid grey; border-radius: 5px; text-align: center; } QProgressBar::chunk { background-color: #f44336; }");
        } else if (systemHealth < 70) {
            systemHealthBar->setStyleSheet("QProgressBar { border: 2px solid grey; border-radius: 5px; text-align: center; } QProgressBar::chunk { background-color: #FF9800; }");
        } else {
            systemHealthBar->setStyleSheet("QProgressBar { border: 2px solid grey; border-radius: 5px; text-align: center; } QProgressBar::chunk { background-color: #4CAF50; }");
        }
    }
}

void MainWindow::onRefreshClicked()
{
    addLogMessage("🔄 System refresh requested");
    updateSystemStatus();
    QMessageBox::information(this, "System Refresh", "System data has been refreshed successfully.");
}

void MainWindow::onSettingsClicked()
{
    mainTabWidget->setCurrentIndex(4); // Switch to Settings tab
    addLogMessage("⚙️ Settings panel opened");
}

void MainWindow::onManualControl()
{
    // Immediate visual feedback
    if (!manualModeActive) {
        manualButton->setText("✋ ACTIVATING...");
        manualButton->setStyleSheet("QPushButton { background-color: #ff5722; color: white; font-size: 14px; padding: 12px 20px; border-radius: 8px; margin: 5px; border: 3px solid #D32F2F; font-weight: bold; }");
        manualButton->repaint();
        QApplication::processEvents();
        QThread::msleep(300);
    }
    
    manualModeActive = !manualModeActive;
    if (manualModeActive) {
        manualButton->setText("✋ MANUAL ON");
        manualButton->setStyleSheet("QPushButton { background-color: #ff5722; color: white; font-size: 14px; padding: 12px 20px; border-radius: 8px; margin: 5px; border: 3px solid #D32F2F; font-weight: bold; } QPushButton:hover { background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 rgba(255,255,255,0.2), stop:1 rgba(255,255,255,0.1)); }");
        autoMode = false;
        autoModeButton->setText("🤖 Auto Mode");
        autoModeButton->setStyleSheet("QPushButton { background-color: #2196F3; color: white; font-size: 14px; padding: 12px 20px; border-radius: 8px; margin: 5px; border: 2px solid #1976D2; font-weight: bold; } QPushButton:hover { background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 rgba(255,255,255,0.2), stop:1 rgba(255,255,255,0.1)); border-width: 3px; } QPushButton:pressed { background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 rgba(0,0,0,0.1), stop:1 rgba(0,0,0,0.2)); }");
        addLogMessage("✋ Manual control activated - Individual intersection control enabled");
        mainTabWidget->setCurrentIndex(1); // Switch to Control tab
        
        // Update control panel status
        QLabel *manualStatusLabel = findChild<QLabel*>("manualStatusLabel");
        if (manualStatusLabel) {
            manualStatusLabel->setText("✋ Manual Mode: ON");
            manualStatusLabel->setStyleSheet("QLabel { font-size: 14px; color: #4CAF50; padding: 5px; background-color: #E8F5E8; border-radius: 5px; font-weight: bold; }");
        }
    } else {
        manualButton->setText("✋ Manual Mode");
        manualButton->setStyleSheet("QPushButton { background-color: #FF9800; color: white; font-size: 14px; padding: 12px 20px; border-radius: 8px; margin: 5px; border: 2px solid #F57C00; font-weight: bold; } QPushButton:hover { background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 rgba(255,255,255,0.2), stop:1 rgba(255,255,255,0.1)); border-width: 3px; } QPushButton:pressed { background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 rgba(0,0,0,0.1), stop:1 rgba(0,0,0,0.2)); }");
        addLogMessage("🤖 Manual control deactivated - Auto mode restored");
        
        // Update control panel status
        QLabel *manualStatusLabel = findChild<QLabel*>("manualStatusLabel");
        if (manualStatusLabel) {
            manualStatusLabel->setText("✋ Manual Mode: OFF");
            manualStatusLabel->setStyleSheet("QLabel { font-size: 14px; color: #f44336; padding: 5px; background-color: #FFEBEE; border-radius: 5px; }");
        }
    }
    updateSystemStatus();
}

void MainWindow::setupControlPanel()
{
    QVBoxLayout *controlLayout = new QVBoxLayout(controlTab);
    
    QLabel *controlTitle = new QLabel("🎛️ Traffic Control Panel", this);
    controlTitle->setStyleSheet("QLabel { font-size: 20px; font-weight: bold; color: #2196F3; margin: 15px; padding: 10px; background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #E3F2FD, stop:1 #BBDEFB); border-radius: 10px; border: 2px solid #2196F3; }");
    controlTitle->setAlignment(Qt::AlignCenter);
    
    // Instructions panel
    QGroupBox *instructionsGroup = new QGroupBox("📋 How to Use", this);
    instructionsGroup->setStyleSheet("QGroupBox { font-weight: bold; font-size: 14px; color: #1976D2; border: 2px solid #2196F3; border-radius: 8px; margin: 5px; padding-top: 10px; } QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px 0 5px; background-color: white; }");
    QVBoxLayout *instructionsLayout = new QVBoxLayout(instructionsGroup);
    
    QLabel *instruction1 = new QLabel("1️⃣ Click 'Manual Mode' on Dashboard first", this);
    QLabel *instruction2 = new QLabel("2️⃣ Click 🔴🟡🟢 buttons to change lights", this);
    QLabel *instruction3 = new QLabel("3️⃣ See tooltips for button functions", this);
    
    instruction1->setStyleSheet("QLabel { font-size: 12px; color: #333; padding: 3px; }");
    instruction2->setStyleSheet("QLabel { font-size: 12px; color: #333; padding: 3px; }");
    instruction3->setStyleSheet("QLabel { font-size: 12px; color: #333; padding: 3px; }");
    
    instructionsLayout->addWidget(instruction1);
    instructionsLayout->addWidget(instruction2);
    instructionsLayout->addWidget(instruction3);
    
    // Control status indicator
    QGroupBox *statusGroup = new QGroupBox("Control Status", this);
    statusGroup->setStyleSheet("QGroupBox { font-weight: bold; font-size: 14px; color: #1976D2; border: 2px solid #2196F3; border-radius: 8px; margin: 5px; padding-top: 10px; } QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px 0 5px; background-color: white; }");
    QHBoxLayout *statusLayout = new QHBoxLayout(statusGroup);
    
    QLabel *manualStatusLabel = new QLabel("✋ Manual Mode: OFF", this);
    manualStatusLabel->setObjectName("manualStatusLabel");
    manualStatusLabel->setStyleSheet("QLabel { font-size: 14px; color: #f44336; padding: 5px; background-color: #FFEBEE; border-radius: 5px; }");
    
    QLabel *instructionLabel = new QLabel("💡 Click 'Manual Mode' button to enable individual control", this);
    instructionLabel->setStyleSheet("QLabel { font-size: 12px; color: #666; padding: 5px; font-style: italic; }");
    
    statusLayout->addWidget(manualStatusLabel);
    statusLayout->addWidget(instructionLabel);
    statusLayout->addStretch();
    
    // Create individual intersection control widgets
    for (int i = 1; i <= 3; i++) {
        QGroupBox *intersectionGroup = new QGroupBox(QString("🚦 Intersection %1").arg(i), this);
        intersectionGroup->setStyleSheet("QGroupBox { font-weight: bold; font-size: 12px; color: #1976D2; border: 1px solid #2196F3; border-radius: 6px; margin: 3px; padding-top: 8px; background-color: #F8F9FA; } QGroupBox::title { subcontrol-origin: margin; left: 8px; padding: 0 5px 0 5px; background-color: white; }");
        QGridLayout *intersectionLayout = new QGridLayout(intersectionGroup);
        intersectionLayout->setSpacing(3);
        intersectionLayout->setContentsMargins(8, 10, 8, 8);
        
        // Create control buttons for each direction
        QStringList directions = {"North", "South", "East", "West"};
        for (int j = 0; j < directions.size(); j++) {
            QPushButton *redBtn = new QPushButton("🔴", this);
            QPushButton *yellowBtn = new QPushButton("🟡", this);
            QPushButton *greenBtn = new QPushButton("🟢", this);
            
            // Very compact button styling
            QString baseButtonStyle = "QPushButton { font-size: 12px; font-weight: bold; padding: 3px 6px; border-radius: 3px; margin: 1px; border: 1px solid; min-width: 35px; min-height: 20px; } QPushButton:hover { background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 rgba(255,255,255,0.2), stop:1 rgba(255,255,255,0.1)); border-width: 2px; } QPushButton:pressed { background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 rgba(0,0,0,0.2), stop:1 rgba(0,0,0,0.4)); }";
            
            redBtn->setStyleSheet(baseButtonStyle + "QPushButton { background-color: #f44336; color: white; border-color: #d32f2f; }");
            yellowBtn->setStyleSheet(baseButtonStyle + "QPushButton { background-color: #ff9800; color: white; border-color: #f57c00; }");
            greenBtn->setStyleSheet(baseButtonStyle + "QPushButton { background-color: #4CAF50; color: white; border-color: #388e3c; }");
            
            // Add tooltips for better understanding
            redBtn->setToolTip(QString("Set %1 direction to RED\nClick to stop traffic in this direction").arg(directions[j]));
            yellowBtn->setToolTip(QString("Set %1 direction to YELLOW\nClick to prepare for stop").arg(directions[j]));
            greenBtn->setToolTip(QString("Set %1 direction to GREEN\nClick to allow traffic in this direction").arg(directions[j]));
            
            QString direction = directions[j];
            connect(redBtn, &QPushButton::clicked, [this, i, direction]() { onIntersectionControl(i, direction); });
            connect(yellowBtn, &QPushButton::clicked, [this, i, direction]() { onIntersectionControl(i, direction); });
            connect(greenBtn, &QPushButton::clicked, [this, i, direction]() { onIntersectionControl(i, direction); });
            
            QLabel *directionLabel = new QLabel(directions[j], this);
            directionLabel->setStyleSheet("QLabel { font-size: 10px; font-weight: bold; color: #333; padding: 2px; background-color: #E3F2FD; border-radius: 3px; }");
            directionLabel->setAlignment(Qt::AlignCenter);
            intersectionLayout->addWidget(directionLabel, j, 0);
            intersectionLayout->addWidget(redBtn, j, 1);
            intersectionLayout->addWidget(yellowBtn, j, 2);
            intersectionLayout->addWidget(greenBtn, j, 3);
        }
        
        intersectionControlWidgets.append(intersectionGroup);
        controlLayout->addWidget(intersectionGroup);
    }
    
    controlLayout->insertWidget(0, controlTitle);
    controlLayout->insertWidget(1, instructionsGroup);
    controlLayout->insertWidget(2, statusGroup);
}

void MainWindow::setupSettingsPanel()
{
    QVBoxLayout *settingsLayout = new QVBoxLayout(settingsTab);
    
    QLabel *settingsTitle = new QLabel("⚙️ System Settings", this);
    settingsTitle->setStyleSheet("QLabel { font-size: 18px; font-weight: bold; color: #2196F3; margin: 10px; }");
    settingsTitle->setAlignment(Qt::AlignCenter);
    
    // Intersection selection
    QGroupBox *intersectionGroup = new QGroupBox("Intersection Settings", this);
    QGridLayout *intersectionLayout = new QGridLayout(intersectionGroup);
    
    intersectionCombo = new QComboBox(this);
    intersectionCombo->addItems({"All Intersections", "Intersection 1", "Intersection 2", "Intersection 3"});
    
    intersectionLayout->addWidget(new QLabel("Select Intersection:"), 0, 0);
    intersectionLayout->addWidget(intersectionCombo, 0, 1);
    
    // Timing settings
    QGroupBox *timingGroup = new QGroupBox("Traffic Light Timing", this);
    QGridLayout *timingLayout = new QGridLayout(timingGroup);
    
    greenDurationSpin = new QSpinBox(this);
    greenDurationSpin->setRange(5, 60);
    greenDurationSpin->setValue(30);
    greenDurationSpin->setSuffix(" seconds");
    
    redDurationSpin = new QSpinBox(this);
    redDurationSpin->setRange(5, 60);
    redDurationSpin->setValue(30);
    redDurationSpin->setSuffix(" seconds");
    
    yellowDurationSpin = new QSpinBox(this);
    yellowDurationSpin->setRange(3, 15);
    yellowDurationSpin->setValue(5);
    yellowDurationSpin->setSuffix(" seconds");
    
    timingLayout->addWidget(new QLabel("Green Duration:"), 0, 0);
    timingLayout->addWidget(greenDurationSpin, 0, 1);
    timingLayout->addWidget(new QLabel("Red Duration:"), 1, 0);
    timingLayout->addWidget(redDurationSpin, 1, 1);
    timingLayout->addWidget(new QLabel("Yellow Duration:"), 2, 0);
    timingLayout->addWidget(yellowDurationSpin, 2, 1);
    
    // System settings
    QGroupBox *systemGroup = new QGroupBox("System Settings", this);
    QVBoxLayout *systemLayout = new QVBoxLayout(systemGroup);
    
    autoModeCheckBox = new QCheckBox("Enable Auto Mode", this);
    autoModeCheckBox->setChecked(true);
    
    soundAlertsCheckBox = new QCheckBox("Enable Sound Alerts", this);
    soundAlertsCheckBox->setChecked(true);
    
    emailAlertsCheckBox = new QCheckBox("Enable Email Alerts", this);
    emailAlertsCheckBox->setChecked(false);
    
    systemLayout->addWidget(autoModeCheckBox);
    systemLayout->addWidget(soundAlertsCheckBox);
    systemLayout->addWidget(emailAlertsCheckBox);
    
    // Update button
    updateSettingsBtn = new QPushButton("💾 Update Settings", this);
    updateSettingsBtn->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; font-size: 14px; padding: 10px; border-radius: 5px; }");
    connect(updateSettingsBtn, &QPushButton::clicked, this, &MainWindow::onUpdateSettings);
    
    settingsLayout->addWidget(settingsTitle);
    settingsLayout->addWidget(intersectionGroup);
    settingsLayout->addWidget(timingGroup);
    settingsLayout->addWidget(systemGroup);
    settingsLayout->addWidget(updateSettingsBtn);
    settingsLayout->addStretch();
}

void MainWindow::setupAnalyticsPanel()
{
    QVBoxLayout *analyticsLayout = new QVBoxLayout(analyticsTab);
    
    QLabel *analyticsTitle = new QLabel("📈 Traffic Analytics", this);
    analyticsTitle->setStyleSheet("QLabel { font-size: 18px; font-weight: bold; color: #2196F3; margin: 10px; }");
    analyticsTitle->setAlignment(Qt::AlignCenter);
    
    // Traffic data table
    QGroupBox *dataGroup = new QGroupBox("Real-time Traffic Data", this);
    QVBoxLayout *dataLayout = new QVBoxLayout(dataGroup);
    
    trafficDataTable = new QTableWidget(3, 4, this);
    trafficDataTable->setHorizontalHeaderLabels({"Intersection", "North", "South", "East", "West"});
    trafficDataTable->setStyleSheet("QTableWidget { gridline-color: #ddd; }");
    trafficDataTable->horizontalHeader()->setStretchLastSection(true);
    
    for (int i = 0; i < 3; i++) {
        trafficDataTable->setItem(i, 0, new QTableWidgetItem(QString("Intersection %1").arg(i + 1)));
        for (int j = 1; j < 5; j++) {
            trafficDataTable->setItem(i, j, new QTableWidgetItem("0"));
        }
    }
    
    dataLayout->addWidget(trafficDataTable);
    
    // Alerts table
    QGroupBox *alertsGroup = new QGroupBox("System Alerts", this);
    QVBoxLayout *alertsLayout = new QVBoxLayout(alertsGroup);
    
    alertsTable = new QTableWidget(0, 4, this);
    alertsTable->setHorizontalHeaderLabels({"Time", "Type", "Location", "Message"});
    alertsTable->setStyleSheet("QTableWidget { gridline-color: #ddd; }");
    alertsTable->horizontalHeader()->setStretchLastSection(true);
    
    alertsLayout->addWidget(alertsTable);
    
    // Analytics text
    QGroupBox *analyticsGroup = new QGroupBox("System Analytics", this);
    QVBoxLayout *analyticsTextLayout = new QVBoxLayout(analyticsGroup);
    
    analyticsText = new QTextEdit(this);
    analyticsText->setReadOnly(true);
    analyticsText->setStyleSheet("QTextEdit { background-color: #f5f5f5; border: 1px solid #ddd; border-radius: 5px; font-family: 'Consolas', monospace; }");
    analyticsText->append("📊 Traffic Control SCADA Analytics\n");
    analyticsText->append("System Performance Metrics:\n");
    analyticsText->append("• Average Response Time: 1.2s\n");
    analyticsText->append("• System Uptime: 99.8%\n");
    analyticsText->append("• Traffic Flow Efficiency: 87%\n");
    analyticsText->append("• Emergency Response Time: 0.8s\n\n");
    analyticsText->append("Recent Activity:\n");
    analyticsText->append("• 15:30 - Intersection 1: Green cycle completed\n");
    analyticsText->append("• 15:28 - Intersection 2: Manual override activated\n");
    analyticsText->append("• 15:25 - System health check passed\n");
    
    analyticsTextLayout->addWidget(analyticsText);
    
    analyticsLayout->addWidget(analyticsTitle);
    analyticsLayout->addWidget(dataGroup);
    analyticsLayout->addWidget(alertsGroup);
    analyticsLayout->addWidget(analyticsGroup);
}

void MainWindow::onIntersectionControl(int intersectionId, const QString &direction)
{
    if (!manualModeActive) {
        QMessageBox::warning(this, "Manual Control", "Please activate Manual Mode first.");
        return;
    }
    
    // Get the clicked button for immediate visual feedback
    QPushButton *sender = qobject_cast<QPushButton*>(QObject::sender());
    if (!sender) return;
    
    // Determine the color based on which button was clicked
    QString color = "RED"; // Default
    QString originalText = sender->text();
    QString originalStyle = sender->styleSheet();
    
    if (sender->text().contains("GREEN")) color = "GREEN";
    else if (sender->text().contains("YELLOW")) color = "YELLOW";
    
    // Immediate visual feedback - button press animation
    QString pressedStyle = "QPushButton { background-color: #333; color: white; font-size: 16px; padding: 15px 20px; border-radius: 8px; margin: 5px; border: 4px solid #000; font-weight: bold; min-width: 120px; min-height: 50px; }";
    sender->setStyleSheet(pressedStyle);
    sender->setText("⚡ " + originalText);
    sender->repaint();
    QApplication::processEvents();
    
    // Brief delay for visual feedback
    QThread::msleep(200);
    
    // Update the traffic light display with animation
    updateLightDisplayWithAnimation(intersectionId, direction, color);
    
    // Restore button appearance
    sender->setText(originalText);
    sender->setStyleSheet(originalStyle);
    sender->repaint();
    
    // Add log message with enhanced formatting
    QString logMessage = QString("🎛️ Manual Control: Intersection %1 %2 → %3").arg(intersectionId).arg(direction).arg(color);
    addLogMessage(logMessage);
    
    // Update system status
    updateSystemStatus();
    
    // Show brief confirmation with enhanced visual feedback
    QLabel *statusLabel = findChild<QLabel*>("statusLabel");
    if (statusLabel) {
        QString originalStatus = statusLabel->text();
        statusLabel->setText("✅ " + logMessage);
        statusLabel->setStyleSheet("QLabel { color: #4CAF50; font-weight: bold; font-size: 14px; background-color: #E8F5E8; padding: 8px; border-radius: 5px; border: 2px solid #4CAF50; }");
        statusLabel->repaint();
        QApplication::processEvents();
        
        // Restore original status after 3 seconds
        QTimer::singleShot(3000, [this, statusLabel, originalStatus]() {
            if (statusLabel) {
                statusLabel->setText(originalStatus);
                statusLabel->setStyleSheet("QLabel { color: #666; font-size: 12px; background-color: transparent; padding: 5px; border: none; }");
            }
        });
    }
    
    // Show brief popup confirmation with clear action
    QString actionText;
    if (color == "GREEN") actionText = "ALLOW traffic";
    else if (color == "YELLOW") actionText = "PREPARE to stop";
    else actionText = "STOP traffic";
    
    QMessageBox::information(this, "✅ Traffic Control", 
        QString("🎛️ Intersection %1 %2\n\n"
                "Action: %3\n"
                "Status: %4\n\n"
                "Change applied successfully!")
        .arg(intersectionId).arg(direction).arg(actionText).arg(color));
}

void MainWindow::onUpdateSettings()
{
    addLogMessage("⚙️ Settings updated:");
    addLogMessage(QString("  • Green Duration: %1s").arg(greenDurationSpin->value()));
    addLogMessage(QString("  • Red Duration: %1s").arg(redDurationSpin->value()));
    addLogMessage(QString("  • Yellow Duration: %1s").arg(yellowDurationSpin->value()));
    addLogMessage(QString("  • Auto Mode: %1").arg(autoModeCheckBox->isChecked() ? "Enabled" : "Disabled"));
    addLogMessage(QString("  • Sound Alerts: %1").arg(soundAlertsCheckBox->isChecked() ? "Enabled" : "Disabled"));
    addLogMessage(QString("  • Email Alerts: %1").arg(emailAlertsCheckBox->isChecked() ? "Enabled" : "Disabled"));
    
    QMessageBox::information(this, "Settings Updated", "All settings have been updated successfully.");
    updateSystemStatus();
}

void MainWindow::loadIntersections()
{
    addLogMessage("🔄 Loading intersection data...");
    
    // Initialize intersection states
    for (int i = 1; i <= 3; i++) {
        QMap<QString, QString> states;
        states["North"] = (i == 1) ? "GREEN" : "RED";
        states["South"] = (i == 1) ? "GREEN" : "RED";
        states["East"] = (i == 2) ? "GREEN" : "RED";
        states["West"] = (i == 2) ? "GREEN" : "RED";
        intersectionStates[i] = states;
        trafficVolumes[i] = QRandomGenerator::global()->bounded(0, 100);
        efficiencyScores[i] = QRandomGenerator::global()->bounded(70, 95);
    }
    
    addLogMessage("✅ Intersection data loaded successfully");
    updateSystemStatus();
}

void MainWindow::updateTrafficData()
{
    // Simulate traffic volume data
    for (int i = 1; i <= 3; i++) {
        trafficVolumes[i] = QRandomGenerator::global()->bounded(0, 100);
        efficiencyScores[i] = QRandomGenerator::global()->bounded(70, 95);
    }

    // AI 이상탐지: 교차로별 최근 교통량 이동 윈도우 기반 z-score 계산
    const int historyWindow = 20;
    for (int i = 1; i <= 3; i++) {
        QList<int> &history = trafficHistory[i];
        history.append(trafficVolumes[i]);
        if (history.size() > historyWindow) history.removeFirst();

        if (history.size() >= 8) {
            double sum = 0;
            for (int v : history) sum += v;
            double mean = sum / history.size();

            double sqSum = 0;
            for (int v : history) sqSum += (v - mean) * (v - mean);
            double stdDev = std::sqrt(sqSum / history.size());

            double zScore = stdDev > 0.001 ? (trafficVolumes[i] - mean) / stdDev : 0;

            if (std::abs(zScore) > 2.0) {
                QString msg = QString("[AI 이상탐지] 교통량 급변 감지 (z-score=%1, 현재=%2, 최근평균=%3)")
                                  .arg(zScore, 0, 'f', 2)
                                  .arg(trafficVolumes[i])
                                  .arg(mean, 0, 'f', 1);
                addAlert("Warning", QString("Intersection %1").arg(i), msg);
            }
        }
    }
    
    // Update traffic data table
    if (trafficDataTable) {
        for (int i = 0; i < 3; i++) {
            for (int j = 1; j < 5; j++) {
                int volume = QRandomGenerator::global()->bounded(0, 50);
                trafficDataTable->setItem(i, j, new QTableWidgetItem(QString::number(volume)));
            }
        }
    }
    
    // Add sample alert occasionally
    if (QRandomGenerator::global()->bounded(0, 10) == 0) {
        QStringList alertTypes = {"Info", "Warning", "Success"};
        QStringList locations = {"System", "Intersection 1", "Intersection 2", "Intersection 3"};
        QStringList messages = {"Traffic flow normal", "High traffic detected", "System maintenance completed", "Emergency vehicle passed"};
        
        addAlert(alertTypes[QRandomGenerator::global()->bounded(0, alertTypes.size())],
                locations[QRandomGenerator::global()->bounded(0, locations.size())],
                messages[QRandomGenerator::global()->bounded(0, messages.size())]);
    }
    
    updateCharts();
    updateSystemStatus();
}

void MainWindow::updateCharts()
{
    if (analyticsText) {
        analyticsText->clear();
        analyticsText->append("📊 Traffic Control SCADA Analytics\n");
        analyticsText->append("System Performance Metrics:\n");
        analyticsText->append(QString("• Average Response Time: %1s\n").arg(1.0 + QRandomGenerator::global()->generateDouble()));
        analyticsText->append(QString("• System Uptime: %1%\n").arg(99.0 + QRandomGenerator::global()->generateDouble()));
        analyticsText->append(QString("• Traffic Flow Efficiency: %1%\n").arg(80 + QRandomGenerator::global()->bounded(0, 20)));
        analyticsText->append(QString("• Emergency Response Time: %1s\n\n").arg(0.5 + QRandomGenerator::global()->generateDouble()));
        
        analyticsText->append("Current Traffic Volumes:\n");
        for (int i = 1; i <= 3; i++) {
            analyticsText->append(QString("• Intersection %1: %2 vehicles/min\n").arg(i).arg(trafficVolumes[i]));
        }
        
        analyticsText->append("\nEfficiency Scores:\n");
        for (int i = 1; i <= 3; i++) {
            analyticsText->append(QString("• Intersection %1: %2%\n").arg(i).arg(efficiencyScores[i], 0, 'f', 1));
        }
    }
}

void MainWindow::addAlert(const QString &type, const QString &location, const QString &message)
{
    if (alertsTable) {
        int row = alertsTable->rowCount();
        alertsTable->insertRow(row);
        
        alertsTable->setItem(row, 0, new QTableWidgetItem(QTime::currentTime().toString("hh:mm:ss")));
        alertsTable->setItem(row, 1, new QTableWidgetItem(type));
        alertsTable->setItem(row, 2, new QTableWidgetItem(location));
        alertsTable->setItem(row, 3, new QTableWidgetItem(message));
        
        // Keep only last 50 alerts
        if (alertsTable->rowCount() > 50) {
            alertsTable->removeRow(0);
        }
    }
    
    addLogMessage(QString("🚨 Alert: [%1] %2 - %3").arg(type).arg(location).arg(message));
}

void MainWindow::onShowAlerts()
{
    mainTabWidget->setCurrentIndex(2); // Switch to Analytics tab
    addLogMessage("📈 Alerts panel opened");
}

void MainWindow::updateDashboardInfo()
{
    // Update current time
    if (currentTimeLabel) {
        currentTimeLabel->setText("🕐 " + QTime::currentTime().toString("hh:mm:ss"));
    }
    
    // Update system status
    if (systemStatusLabel) {
        if (emergencyMode) {
            systemStatusLabel->setText("🔴 Emergency Mode");
            systemStatusLabel->setStyleSheet("QLabel { font-size: 16px; font-weight: bold; color: #f44336; padding: 8px; background-color: #FFEBEE; border-radius: 5px; }");
        } else if (autoMode) {
            systemStatusLabel->setText("🤖 Auto Mode");
            systemStatusLabel->setStyleSheet("QLabel { font-size: 16px; font-weight: bold; color: #4CAF50; padding: 8px; background-color: #E8F5E8; border-radius: 5px; }");
        } else {
            systemStatusLabel->setText("✋ Manual Mode");
            systemStatusLabel->setStyleSheet("QLabel { font-size: 16px; font-weight: bold; color: #FF9800; padding: 8px; background-color: #FFF3E0; border-radius: 5px; }");
        }
    }
    
    // Update traffic flow (simulate real-time data)
    if (trafficFlowLabel && trafficFlowBar) {
        int flowValue = 60 + (QRandomGenerator::global()->bounded(40)); // Random between 60-100
        trafficFlowBar->setValue(flowValue);
        
        if (flowValue >= 80) {
            trafficFlowLabel->setText("🚗 Traffic Flow: Heavy");
            trafficFlowLabel->setStyleSheet("QLabel { font-size: 14px; color: #f44336; padding: 8px; background-color: #FFEBEE; border-radius: 5px; }");
        } else if (flowValue >= 60) {
            trafficFlowLabel->setText("🚗 Traffic Flow: Normal");
            trafficFlowLabel->setStyleSheet("QLabel { font-size: 14px; color: #2196F3; padding: 8px; background-color: #E3F2FD; border-radius: 5px; }");
        } else {
            trafficFlowLabel->setText("🚗 Traffic Flow: Light");
            trafficFlowLabel->setStyleSheet("QLabel { font-size: 14px; color: #4CAF50; padding: 8px; background-color: #E8F5E8; border-radius: 5px; }");
        }
    }
    
    // Update efficiency
    if (efficiencyLabel && efficiencyBar) {
        int efficiencyValue = 75 + (QRandomGenerator::global()->bounded(20)); // Random between 75-95
        if (autoMode) efficiencyValue += 5; // Auto mode is more efficient
        if (emergencyMode) efficiencyValue -= 10; // Emergency mode reduces efficiency
        
        efficiencyBar->setValue(efficiencyValue);
        efficiencyLabel->setText("⚡ Efficiency: " + QString::number(efficiencyValue) + "%");
        
        if (efficiencyValue >= 90) {
            efficiencyLabel->setStyleSheet("QLabel { font-size: 14px; color: #4CAF50; padding: 8px; background-color: #E8F5E8; border-radius: 5px; }");
        } else if (efficiencyValue >= 75) {
            efficiencyLabel->setStyleSheet("QLabel { font-size: 14px; color: #FF9800; padding: 8px; background-color: #FFF3E0; border-radius: 5px; }");
        } else {
            efficiencyLabel->setStyleSheet("QLabel { font-size: 14px; color: #f44336; padding: 8px; background-color: #FFEBEE; border-radius: 5px; }");
        }
    }
}

void MainWindow::initializeDatabase()
{
    // Setup database connection
    QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL");
    db.setHostName("127.0.0.1");
    db.setDatabaseName("TrafficControlDB");
    db.setUserName("root");
    db.setPassword("1234");
    
    if (!db.open()) {
        addLogMessage("❌ Database connection failed: " + db.lastError().text());
        addLogMessage("⚠️ Running in offline mode - database features disabled");
        return;
    }
    
    addLogMessage("✅ Database connected successfully");
    addLogMessage("💾 TrafficControlDB is ready for operations");
    
    // Load initial data from database
    loadTrafficLightsFromDatabase();
}

void MainWindow::loadTrafficLightsFromDatabase()
{
    QSqlQuery query;
    query.prepare("SELECT intersection_id, direction, current_state FROM traffic_lights WHERE is_active = 1");
    
    if (!query.exec()) {
        addLogMessage("❌ Failed to load traffic lights from database: " + query.lastError().text());
        return;
    }
    
    while (query.next()) {
        int intersectionId = query.value(0).toInt();
        QString direction = query.value(1).toString();
        QString state = query.value(2).toString();
        
        updateLightDisplay(intersectionId, direction, state);
    }
    
    addLogMessage("📊 Traffic lights loaded from database");
}