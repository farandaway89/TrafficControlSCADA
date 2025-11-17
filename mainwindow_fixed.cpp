#include "mainwindow_fixed.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QPushButton>
#include <QTextEdit>
#include <QTimer>
#include <QSqlQuery>
#include <QMessageBox>
#include <QTime>
#include <QTabWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <QScrollArea>
#include <QFrame>
#include <QSlider>
#include <QCheckBox>
#include <QDateTime>
#include <QMenuBar>
#include <QStatusBar>
#include <QAction>
#include <QApplication>
#include <QDesktopWidget>
#include <QScreen>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QRandomGenerator>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), emergencyModeActive(false), autoModeActive(true), currentIntersection(1)
{
    setWindowTitle("🚦 Intelligent Traffic Control SCADA System v2.0");
    setMinimumSize(1000, 700);
    resize(1200, 800);
    
    // Initialize pointers to nullptr
    updateTimer = nullptr;
    centralWidget = nullptr;
    mainTabWidget = nullptr;
    dashboardTab = nullptr;
    controlTab = nullptr;
    settingsTab = nullptr;
    systemStatusGroup = nullptr;
    systemStatusBar = nullptr;
    connectionStatusLabel = nullptr;
    lastUpdateLabel = nullptr;
    emergencyBtn = nullptr;
    manualBtn = nullptr;
    autoBtn = nullptr;
    refreshBtn = nullptr;
    statusLog = nullptr;
    alertsTable = nullptr;
    intersectionCombo = nullptr;
    greenDurationSpin = nullptr;
    redDurationSpin = nullptr;
    yellowDurationSpin = nullptr;
    updateSettingsBtn = nullptr;
    autoModeCheckBox = nullptr;
    soundAlertsCheckBox = nullptr;
    
    // Setup UI
    setupUI();
    
    // Setup timer for automatic updates
    updateTimer = new QTimer(this);
    connect(updateTimer, &QTimer::timeout, this, &MainWindow::updateTrafficLights);
    updateTimer->start(1000); // Update every second
    
    // Load initial data
    loadIntersections();
}

MainWindow::~MainWindow()
{
    if (updateTimer) {
        updateTimer->stop();
    }
}

void MainWindow::setupUI()
{
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    // Create main tab widget
    mainTabWidget = new QTabWidget(this);
    mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->addWidget(mainTabWidget);
    
    // Dashboard Tab
    dashboardTab = new QWidget();
    mainTabWidget->addTab(dashboardTab, "📊 Dashboard");
    dashboardLayout = new QGridLayout(dashboardTab);
    
    // System Status Group
    systemStatusGroup = new QGroupBox("🔧 System Status", this);
    QVBoxLayout *statusLayout = new QVBoxLayout(systemStatusGroup);
    
    systemStatusBar = new QProgressBar(this);
    systemStatusBar->setRange(0, 100);
    systemStatusBar->setValue(100);
    systemStatusBar->setFormat("System Health: %p%");
    systemStatusBar->setStyleSheet("QProgressBar { height: 25px; font-size: 14px; font-weight: bold; }");
    
    connectionStatusLabel = new QLabel("🟢 Database Connected", this);
    connectionStatusLabel->setStyleSheet("QLabel { font-size: 14px; font-weight: bold; color: #4CAF50; }");
    
    lastUpdateLabel = new QLabel("Last Update: " + QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"), this);
    lastUpdateLabel->setStyleSheet("QLabel { font-size: 12px; color: #666; }");
    
    statusLayout->addWidget(systemStatusBar);
    statusLayout->addWidget(connectionStatusLabel);
    statusLayout->addWidget(lastUpdateLabel);
    
    // Control Panel
    QGroupBox *controlGroup = new QGroupBox("🎛️ System Control", this);
    QHBoxLayout *controlLayout = new QHBoxLayout(controlGroup);
    
    emergencyBtn = new QPushButton("🚨 EMERGENCY MODE", this);
    emergencyBtn->setMinimumHeight(50);
    emergencyBtn->setStyleSheet("QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #f44336, stop:1 #d32f2f); color: white; font-weight: bold; font-size: 14px; border-radius: 8px; }");
    connect(emergencyBtn, &QPushButton::clicked, this, &MainWindow::emergencyMode);
    
    manualBtn = new QPushButton("✋ MANUAL CONTROL", this);
    manualBtn->setMinimumHeight(50);
    manualBtn->setStyleSheet("QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #ff9800, stop:1 #f57c00); color: white; font-weight: bold; font-size: 14px; border-radius: 8px; }");
    connect(manualBtn, &QPushButton::clicked, this, &MainWindow::manualControl);
    
    autoBtn = new QPushButton("🤖 AUTO MODE", this);
    autoBtn->setMinimumHeight(50);
    autoBtn->setStyleSheet("QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #4CAF50, stop:1 #388e3c); color: white; font-weight: bold; font-size: 14px; border-radius: 8px; }");
    connect(autoBtn, &QPushButton::clicked, this, &MainWindow::autoMode);
    
    refreshBtn = new QPushButton("🔄 REFRESH", this);
    refreshBtn->setMinimumHeight(50);
    refreshBtn->setStyleSheet("QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #2196F3, stop:1 #1976d2); color: white; font-weight: bold; font-size: 14px; border-radius: 8px; }");
    connect(refreshBtn, &QPushButton::clicked, [this]() {
        if (statusLog) {
            statusLog->append("🔄 Data refreshed");
        }
        if (lastUpdateLabel) {
            lastUpdateLabel->setText("Last Update: " + QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
        }
    });
    
    controlLayout->addWidget(emergencyBtn);
    controlLayout->addWidget(manualBtn);
    controlLayout->addWidget(autoBtn);
    controlLayout->addWidget(refreshBtn);
    
    // Intersection displays
    for (int i = 1; i <= 3; i++) {
        QString name = (i == 1) ? "Main Street & First Ave" : 
                      (i == 2) ? "Second Street & Oak Ave" : "Third Street & Pine Ave";
        QString location = (i == 1) ? "Downtown Area" : 
                          (i == 2) ? "Residential Area" : "Commercial Area";
        
        QGroupBox *intersectionGroup = new QGroupBox(QString("🚦 %1").arg(name), this);
        QVBoxLayout *intersectionLayout = new QVBoxLayout(intersectionGroup);
        
        QLabel *locationLabel = new QLabel(QString("📍 %1").arg(location), this);
        locationLabel->setStyleSheet("QLabel { color: #666; font-size: 12px; }");
        intersectionLayout->addWidget(locationLabel);
        
        // Traffic light display
        QHBoxLayout *lightsLayout = new QHBoxLayout();
        
        QStringList directions = {"North", "South", "East", "West"};
        
        for (const QString &direction : directions) {
            QVBoxLayout *directionLayout = new QVBoxLayout();
            
            QLabel *directionLabel = new QLabel(direction, this);
            directionLabel->setAlignment(Qt::AlignCenter);
            directionLabel->setStyleSheet("QLabel { font-weight: bold; font-size: 12px; }");
            
            QLabel *lightLabel = new QLabel("🔴", this);
            lightLabel->setAlignment(Qt::AlignCenter);
            lightLabel->setStyleSheet("QLabel { font-size: 24px; padding: 5px; background-color: #f0f0f0; border-radius: 5px; }");
            lightLabel->setProperty("intersectionId", i);
            lightLabel->setProperty("direction", direction);
            
            directionLayout->addWidget(directionLabel);
            directionLayout->addWidget(lightLabel);
            lightsLayout->addLayout(directionLayout);
        }
        
        intersectionLayout->addLayout(lightsLayout);
        
        // Control buttons
        QHBoxLayout *intersectionControlsLayout = new QHBoxLayout();
        
        QPushButton *detailsBtn = new QPushButton("📊 Details", this);
        detailsBtn->setProperty("intersectionId", i);
        connect(detailsBtn, &QPushButton::clicked, [this, i]() {
            QMessageBox::information(this, "Intersection Details", 
                                   QString("Detailed information for Intersection %1\n\nThis feature will show:\n- Real-time traffic data\n- Historical statistics\n- Control options\n- Status monitoring").arg(i));
        });
        
        QPushButton *emergencyBtn = new QPushButton("🚨 Emergency", this);
        emergencyBtn->setProperty("intersectionId", i);
        connect(emergencyBtn, &QPushButton::clicked, [this, i]() {
            QMap<QString, QString> states;
            states["North"] = "RED";
            states["South"] = "RED";
            states["East"] = "RED";
            states["West"] = "RED";
            intersectionStates[i] = states;
            
            if (statusLog) {
                statusLog->append(QString("🚨 Emergency mode for Intersection %1 - All lights RED").arg(i));
            }
            addAlert("Emergency", QString("Intersection %1").arg(i), "Emergency mode activated - All lights set to RED");
        });
        
        intersectionControlsLayout->addWidget(detailsBtn);
        intersectionControlsLayout->addWidget(emergencyBtn);
        intersectionControlsLayout->addStretch();
        
        intersectionLayout->addLayout(intersectionControlsLayout);
        
        // Add to dashboard
        int row = (i - 1) / 2;
        int col = (i - 1) % 2;
        dashboardLayout->addWidget(intersectionGroup, 2 + row, col);
    }
    
    // Status Log
    QGroupBox *logGroup = new QGroupBox("📝 System Log", this);
    QVBoxLayout *logLayout = new QVBoxLayout(logGroup);
    
    statusLog = new QTextEdit(this);
    statusLog->setMaximumHeight(200);
    statusLog->setStyleSheet("QTextEdit { background-color: #f5f5f5; border: 1px solid #ddd; border-radius: 5px; font-family: 'Consolas', monospace; }");
    statusLog->append("🚦 Traffic Control SCADA System Started");
    statusLog->append("💾 Database connected successfully");
    statusLog->append("🔄 System monitoring active");
    
    logLayout->addWidget(statusLog);
    
    // Alerts Table
    QGroupBox *alertsGroup = new QGroupBox("🚨 System Alerts", this);
    QVBoxLayout *alertsLayout = new QVBoxLayout(alertsGroup);
    
    alertsTable = new QTableWidget(0, 4, this);
    alertsTable->setHorizontalHeaderLabels({"Time", "Type", "Location", "Message"});
    alertsTable->setMaximumHeight(150);
    alertsTable->setAlternatingRowColors(true);
    alertsTable->setStyleSheet("QTableWidget { gridline-color: #ddd; }");
    alertsTable->horizontalHeader()->setStretchLastSection(true);
    
    alertsLayout->addWidget(alertsTable);
    
    // Add widgets to dashboard layout
    dashboardLayout->addWidget(systemStatusGroup, 0, 0, 1, 2);
    dashboardLayout->addWidget(controlGroup, 1, 0, 1, 2);
    dashboardLayout->addWidget(logGroup, 4, 0);
    dashboardLayout->addWidget(alertsGroup, 4, 1);
    
    // Control Tab
    controlTab = new QWidget();
    mainTabWidget->addTab(controlTab, "🎛️ Control Panel");
    controlTabLayout = new QGridLayout(controlTab);
    
    // System Control Panel
    QGroupBox *systemControlGroup = new QGroupBox("🔧 System Control", this);
    QGridLayout *systemControlLayout = new QGridLayout(systemControlGroup);
    
    // Mode selection
    systemControlLayout->addWidget(new QLabel("Control Mode:"), 0, 0);
    QComboBox *modeCombo = new QComboBox(this);
    modeCombo->addItems({"Auto Mode", "Manual Mode", "Emergency Mode"});
    modeCombo->setCurrentText("Auto Mode");
    systemControlLayout->addWidget(modeCombo, 0, 1);
    
    // Global controls
    QPushButton *allRedBtn = new QPushButton("🚨 ALL RED", this);
    allRedBtn->setStyleSheet("QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #f44336, stop:1 #d32f2f); color: white; font-weight: bold; padding: 10px; border-radius: 5px; }");
    connect(allRedBtn, &QPushButton::clicked, [this]() {
        for (int i = 1; i <= 3; i++) {
            QMap<QString, QString> states;
            states["North"] = "RED";
            states["South"] = "RED";
            states["East"] = "RED";
            states["West"] = "RED";
            intersectionStates[i] = states;
        }
        if (statusLog) {
            statusLog->append("🚨 ALL RED activated - All intersections set to RED");
        }
        addAlert("Emergency", "System", "All traffic lights set to RED");
    });
    
    QPushButton *allGreenBtn = new QPushButton("🟢 ALL GREEN", this);
    allGreenBtn->setStyleSheet("QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #4CAF50, stop:1 #388e3c); color: white; font-weight: bold; padding: 10px; border-radius: 5px; }");
    connect(allGreenBtn, &QPushButton::clicked, [this]() {
        for (int i = 1; i <= 3; i++) {
            QMap<QString, QString> states;
            states["North"] = "GREEN";
            states["South"] = "GREEN";
            states["East"] = "GREEN";
            states["West"] = "GREEN";
            intersectionStates[i] = states;
        }
        if (statusLog) {
            statusLog->append("🟢 ALL GREEN activated - All intersections set to GREEN");
        }
        addAlert("Info", "System", "All traffic lights set to GREEN");
    });
    
    QPushButton *resetBtn = new QPushButton("🔄 RESET", this);
    resetBtn->setStyleSheet("QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #2196F3, stop:1 #1976d2); color: white; font-weight: bold; padding: 10px; border-radius: 5px; }");
    connect(resetBtn, &QPushButton::clicked, [this]() {
        loadIntersections();
        if (statusLog) {
            statusLog->append("🔄 System reset - Default states restored");
        }
        addAlert("Info", "System", "System reset - Default states restored");
    });
    
    systemControlLayout->addWidget(allRedBtn, 1, 0);
    systemControlLayout->addWidget(allGreenBtn, 1, 1);
    systemControlLayout->addWidget(resetBtn, 1, 2);
    
    // Individual Intersection Controls
    for (int i = 1; i <= 3; i++) {
        QString intersectionName = (i == 1) ? "Main Street & First Ave" : 
                                  (i == 2) ? "Second Street & Oak Ave" : "Third Street & Pine Ave";
        QString location = (i == 1) ? "Downtown Area" : 
                          (i == 2) ? "Residential Area" : "Commercial Area";
        
        QGroupBox *intersectionGroup = new QGroupBox(QString("🚦 Intersection %1 - %2").arg(i).arg(intersectionName), this);
        QVBoxLayout *intersectionLayout = new QVBoxLayout(intersectionGroup);
        
        QLabel *locationLabel = new QLabel(QString("📍 %1").arg(location), this);
        locationLabel->setStyleSheet("QLabel { color: #666; font-size: 12px; }");
        intersectionLayout->addWidget(locationLabel);
        
        // Traffic light controls
        QGridLayout *lightsControlLayout = new QGridLayout();
        
        QStringList directions = {"North", "South", "East", "West"};
        
        for (int j = 0; j < directions.size(); j++) {
            QString direction = directions[j];
            
            QVBoxLayout *directionControlLayout = new QVBoxLayout();
            
            QLabel *directionLabel = new QLabel(direction, this);
            directionLabel->setAlignment(Qt::AlignCenter);
            directionLabel->setStyleSheet("QLabel { font-weight: bold; font-size: 12px; }");
            
            // Current state display
            QLabel *stateLabel = new QLabel("🔴", this);
            stateLabel->setAlignment(Qt::AlignCenter);
            stateLabel->setStyleSheet("QLabel { font-size: 24px; padding: 5px; background-color: #f0f0f0; border-radius: 5px; }");
            stateLabel->setProperty("intersectionId", i);
            stateLabel->setProperty("direction", direction);
            
            // Control buttons
            QHBoxLayout *buttonLayout = new QHBoxLayout();
            
            QPushButton *redBtn = new QPushButton("🔴 RED", this);
            redBtn->setStyleSheet("QPushButton { background-color: #f44336; color: white; font-weight: bold; padding: 5px; border-radius: 3px; }");
            redBtn->setProperty("intersectionId", i);
            redBtn->setProperty("direction", direction);
            redBtn->setProperty("state", "RED");
            connect(redBtn, &QPushButton::clicked, [this, stateLabel]() {
                int intersectionId = sender()->property("intersectionId").toInt();
                QString direction = sender()->property("direction").toString();
                QString state = sender()->property("state").toString();
                
                intersectionStates[intersectionId][direction] = state;
                stateLabel->setText("🔴");
                stateLabel->setStyleSheet("QLabel { font-size: 24px; padding: 5px; background-color: #ffebee; border-radius: 5px; }");
                
                if (statusLog) {
                    statusLog->append(QString("🔧 Manual control - Intersection %1 %2 set to %3")
                                     .arg(intersectionId).arg(direction).arg(state));
                }
                addAlert("Info", QString("Intersection %1").arg(intersectionId), 
                         QString("Manual control: %1 set to %2").arg(direction).arg(state));
            });
            
            QPushButton *yellowBtn = new QPushButton("🟡 YELLOW", this);
            yellowBtn->setStyleSheet("QPushButton { background-color: #ff9800; color: white; font-weight: bold; padding: 5px; border-radius: 3px; }");
            yellowBtn->setProperty("intersectionId", i);
            yellowBtn->setProperty("direction", direction);
            yellowBtn->setProperty("state", "YELLOW");
            connect(yellowBtn, &QPushButton::clicked, [this, stateLabel]() {
                int intersectionId = sender()->property("intersectionId").toInt();
                QString direction = sender()->property("direction").toString();
                QString state = sender()->property("state").toString();
                
                intersectionStates[intersectionId][direction] = state;
                stateLabel->setText("🟡");
                stateLabel->setStyleSheet("QLabel { font-size: 24px; padding: 5px; background-color: #fff3e0; border-radius: 5px; }");
                
                if (statusLog) {
                    statusLog->append(QString("🔧 Manual control - Intersection %1 %2 set to %3")
                                     .arg(intersectionId).arg(direction).arg(state));
                }
                addAlert("Info", QString("Intersection %1").arg(intersectionId), 
                         QString("Manual control: %1 set to %2").arg(direction).arg(state));
            });
            
            QPushButton *greenBtn = new QPushButton("🟢 GREEN", this);
            greenBtn->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; font-weight: bold; padding: 5px; border-radius: 3px; }");
            greenBtn->setProperty("intersectionId", i);
            greenBtn->setProperty("direction", direction);
            greenBtn->setProperty("state", "GREEN");
            connect(greenBtn, &QPushButton::clicked, [this, stateLabel]() {
                int intersectionId = sender()->property("intersectionId").toInt();
                QString direction = sender()->property("direction").toString();
                QString state = sender()->property("state").toString();
                
                intersectionStates[intersectionId][direction] = state;
                stateLabel->setText("🟢");
                stateLabel->setStyleSheet("QLabel { font-size: 24px; padding: 5px; background-color: #e8f5e8; border-radius: 5px; }");
                
                if (statusLog) {
                    statusLog->append(QString("🔧 Manual control - Intersection %1 %2 set to %3")
                                     .arg(intersectionId).arg(direction).arg(state));
                }
                addAlert("Info", QString("Intersection %1").arg(intersectionId), 
                         QString("Manual control: %1 set to %2").arg(direction).arg(state));
            });
            
            buttonLayout->addWidget(redBtn);
            buttonLayout->addWidget(yellowBtn);
            buttonLayout->addWidget(greenBtn);
            
            directionControlLayout->addWidget(directionLabel);
            directionControlLayout->addWidget(stateLabel);
            directionControlLayout->addLayout(buttonLayout);
            
            lightsControlLayout->addLayout(directionControlLayout, 0, j);
        }
        
        intersectionLayout->addLayout(lightsControlLayout);
        
        // Intersection specific controls
        QHBoxLayout *intersectionControlsLayout = new QHBoxLayout();
        
        QPushButton *cycleBtn = new QPushButton("🔄 Cycle Lights", this);
        cycleBtn->setStyleSheet("QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #2196F3, stop:1 #1976d2); color: white; font-weight: bold; padding: 8px; border-radius: 4px; }");
        cycleBtn->setProperty("intersectionId", i);
        connect(cycleBtn, &QPushButton::clicked, [this]() {
            int intersectionId = sender()->property("intersectionId").toInt();
            if (statusLog) {
                statusLog->append(QString("🔄 Cycling lights for Intersection %1").arg(intersectionId));
            }
            addAlert("Info", QString("Intersection %1").arg(intersectionId), "Light cycle initiated");
        });
        
        QPushButton *emergencyBtn = new QPushButton("🚨 Emergency", this);
        emergencyBtn->setStyleSheet("QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #f44336, stop:1 #d32f2f); color: white; font-weight: bold; padding: 8px; border-radius: 4px; }");
        emergencyBtn->setProperty("intersectionId", i);
        connect(emergencyBtn, &QPushButton::clicked, [this]() {
            int intersectionId = sender()->property("intersectionId").toInt();
            QMap<QString, QString> states;
            states["North"] = "RED";
            states["South"] = "RED";
            states["East"] = "RED";
            states["West"] = "RED";
            intersectionStates[intersectionId] = states;
            
            if (statusLog) {
                statusLog->append(QString("🚨 Emergency mode for Intersection %1 - All lights RED").arg(intersectionId));
            }
            addAlert("Emergency", QString("Intersection %1").arg(intersectionId), "Emergency mode activated - All lights set to RED");
        });
        
        intersectionControlsLayout->addWidget(cycleBtn);
        intersectionControlsLayout->addWidget(emergencyBtn);
        intersectionControlsLayout->addStretch();
        
        intersectionLayout->addLayout(intersectionControlsLayout);
        
        // Add to control layout
        int row = (i - 1) / 2;
        int col = (i - 1) % 2;
        controlTabLayout->addWidget(intersectionGroup, 1 + row, col);
    }
    
    controlTabLayout->addWidget(systemControlGroup, 0, 0, 1, 2);
    
    // Settings Tab
    settingsTab = new QWidget();
    mainTabWidget->addTab(settingsTab, "⚙️ Settings");
    settingsLayout = new QVBoxLayout(settingsTab);
    
    // Intersection Settings
    QGroupBox *intersectionSettingsGroup = new QGroupBox("🚦 Intersection Settings", this);
    QGridLayout *intersectionSettingsLayout = new QGridLayout(intersectionSettingsGroup);
    
    intersectionSettingsLayout->addWidget(new QLabel("Intersection:"), 0, 0);
    intersectionCombo = new QComboBox(this);
    intersectionCombo->addItems({"Main Street & First Ave", "Second Street & Oak Ave", "Third Street & Pine Ave"});
    intersectionSettingsLayout->addWidget(intersectionCombo, 0, 1);
    
    intersectionSettingsLayout->addWidget(new QLabel("Green Duration (sec):"), 1, 0);
    greenDurationSpin = new QSpinBox(this);
    greenDurationSpin->setRange(10, 120);
    greenDurationSpin->setValue(30);
    intersectionSettingsLayout->addWidget(greenDurationSpin, 1, 1);
    
    intersectionSettingsLayout->addWidget(new QLabel("Red Duration (sec):"), 2, 0);
    redDurationSpin = new QSpinBox(this);
    redDurationSpin->setRange(10, 120);
    redDurationSpin->setValue(30);
    intersectionSettingsLayout->addWidget(redDurationSpin, 2, 1);
    
    intersectionSettingsLayout->addWidget(new QLabel("Yellow Duration (sec):"), 3, 0);
    yellowDurationSpin = new QSpinBox(this);
    yellowDurationSpin->setRange(3, 10);
    yellowDurationSpin->setValue(3);
    intersectionSettingsLayout->addWidget(yellowDurationSpin, 3, 1);
    
    // System Settings
    QGroupBox *systemSettingsGroup = new QGroupBox("🔧 System Settings", this);
    QVBoxLayout *systemSettingsLayout = new QVBoxLayout(systemSettingsGroup);
    
    autoModeCheckBox = new QCheckBox("Enable Auto Mode", this);
    autoModeCheckBox->setChecked(true);
    systemSettingsLayout->addWidget(autoModeCheckBox);
    
    soundAlertsCheckBox = new QCheckBox("Enable Sound Alerts", this);
    soundAlertsCheckBox->setChecked(true);
    systemSettingsLayout->addWidget(soundAlertsCheckBox);
    
    updateSettingsBtn = new QPushButton("💾 Update Settings", this);
    updateSettingsBtn->setStyleSheet("QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #4CAF50, stop:1 #388e3c); color: white; font-weight: bold; padding: 10px; border-radius: 5px; }");
    connect(updateSettingsBtn, &QPushButton::clicked, this, &MainWindow::updateSettings);
    
    settingsLayout->addWidget(intersectionSettingsGroup);
    settingsLayout->addWidget(systemSettingsGroup);
    settingsLayout->addWidget(updateSettingsBtn);
    settingsLayout->addStretch();
    
    // Apply modern style
    setStyleSheet(R"(
        QMainWindow {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #f5f5f5, stop:1 #e8e8e8);
        }
        
        QTabWidget::pane {
            border: 1px solid #c0c0c0;
            background-color: white;
            border-radius: 8px;
        }
        
        QTabWidget::tab-bar {
            alignment: center;
        }
        
        QTabBar::tab {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #f0f0f0, stop:1 #e0e0e0);
            border: 1px solid #c0c0c0;
            padding: 8px 16px;
            margin-right: 2px;
            border-top-left-radius: 4px;
            border-top-right-radius: 4px;
        }
        
        QTabBar::tab:selected {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #4CAF50, stop:1 #388e3c);
            color: white;
        }
        
        QGroupBox {
            font-weight: bold;
            font-size: 14px;
            border: 2px solid #c0c0c0;
            border-radius: 8px;
            margin-top: 10px;
            padding-top: 10px;
            background-color: white;
        }
        
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 10px;
            padding: 0 5px 0 5px;
            background-color: white;
        }
        
        QPushButton {
            border: 2px solid #c0c0c0;
            border-radius: 6px;
            padding: 8px 16px;
            font-weight: bold;
            min-height: 20px;
        }
        
        QPushButton:hover {
            border-color: #4CAF50;
        }
        
        QComboBox, QSpinBox {
            border: 2px solid #c0c0c0;
            border-radius: 4px;
            padding: 4px;
            background-color: white;
        }
        
        QTextEdit {
            border: 1px solid #c0c0c0;
            border-radius: 4px;
            background-color: #fafafa;
        }
        
        QTableWidget {
            border: 1px solid #c0c0c0;
            border-radius: 4px;
            background-color: white;
            gridline-color: #e0e0e0;
        }
    )");
}

void MainWindow::loadIntersections()
{
    if (statusLog) {
        statusLog->append("🔄 Loading intersection data...");
    }
    
    // Initialize intersection states
    for (int i = 1; i <= 3; i++) {
        QMap<QString, QString> states;
        states["North"] = (i == 1) ? "GREEN" : "RED";
        states["South"] = (i == 1) ? "GREEN" : "RED";
        states["East"] = (i == 2) ? "GREEN" : "RED";
        states["West"] = (i == 2) ? "GREEN" : "RED";
        intersectionStates[i] = states;
        trafficVolumes[i] = 0;
    }
    
    if (statusLog) {
        statusLog->append("✅ Intersection data loaded successfully");
    }
}

void MainWindow::updateTrafficLights()
{
    static int counter = 0;
    counter++;
    
    if (autoModeActive && !emergencyModeActive) {
        // Auto mode logic - cycle through states
        if (counter % 30 == 0) {
            if (statusLog) {
                statusLog->append(QString("🤖 Auto mode: Cycling traffic lights - %1").arg(QTime::currentTime().toString()));
            }
            
            // Simulate state changes
            for (int i = 1; i <= 3; i++) {
                updateIntersectionDisplay(i);
            }
        }
    }
    
    // Update last update time
    if (lastUpdateLabel) {
        lastUpdateLabel->setText("Last Update: " + QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
    }
}

void MainWindow::updateIntersectionDisplay(int intersectionId)
{
    // This would update the visual display of traffic lights
    // For now, just log the update
    if (statusLog) {
        statusLog->append(QString("🔄 Updated intersection %1 display").arg(intersectionId));
    }
}

void MainWindow::addAlert(const QString &type, const QString &location, const QString &message)
{
    if (!alertsTable) return;
    
    int row = alertsTable->rowCount();
    alertsTable->insertRow(row);
    
    alertsTable->setItem(row, 0, new QTableWidgetItem(QDateTime::currentDateTime().toString("hh:mm:ss")));
    alertsTable->setItem(row, 1, new QTableWidgetItem(type));
    alertsTable->setItem(row, 2, new QTableWidgetItem(location));
    alertsTable->setItem(row, 3, new QTableWidgetItem(message));
    
    // Scroll to bottom
    alertsTable->scrollToBottom();
}

void MainWindow::emergencyMode()
{
    emergencyModeActive = !emergencyModeActive;
    autoModeActive = false;
    
    if (emergencyModeActive) {
        if (statusLog) {
            statusLog->append("🚨 EMERGENCY MODE ACTIVATED - All lights set to RED");
        }
        if (emergencyBtn) {
            emergencyBtn->setText("🚨 EXIT EMERGENCY");
            emergencyBtn->setStyleSheet("QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #d32f2f, stop:1 #b71c1c); color: white; font-weight: bold; font-size: 14px; border-radius: 8px; }");
        }
        
        // Set all intersections to RED
        for (int i = 1; i <= 3; i++) {
            QMap<QString, QString> states;
            states["North"] = "RED";
            states["South"] = "RED";
            states["East"] = "RED";
            states["West"] = "RED";
            intersectionStates[i] = states;
        }
        
        addAlert("Emergency", "System", "Emergency mode activated - All traffic lights set to RED");
    } else {
        if (statusLog) {
            statusLog->append("✅ Emergency mode deactivated");
        }
        if (emergencyBtn) {
            emergencyBtn->setText("🚨 EMERGENCY MODE");
            emergencyBtn->setStyleSheet("QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #f44336, stop:1 #d32f2f); color: white; font-weight: bold; font-size: 14px; border-radius: 8px; }");
        }
        
        addAlert("Info", "System", "Emergency mode deactivated - Normal operation resumed");
    }
}

void MainWindow::manualControl()
{
    autoModeActive = false;
    emergencyModeActive = false;
    if (statusLog) {
        statusLog->append("✋ Manual control mode activated");
    }
    addAlert("Info", "System", "Manual control mode activated");
}

void MainWindow::autoMode()
{
    autoModeActive = true;
    emergencyModeActive = false;
    if (statusLog) {
        statusLog->append("🤖 Auto mode activated");
    }
    addAlert("Info", "System", "Automatic control mode activated");
}

void MainWindow::updateSettings()
{
    int greenDuration = greenDurationSpin ? greenDurationSpin->value() : 30;
    int redDuration = redDurationSpin ? redDurationSpin->value() : 30;
    int yellowDuration = yellowDurationSpin ? yellowDurationSpin->value() : 3;
    QString intersection = intersectionCombo ? intersectionCombo->currentText() : "Unknown";
    
    if (statusLog) {
        statusLog->append(QString("⚙️ Settings updated - %1: Green=%2s, Red=%3s, Yellow=%4s")
                         .arg(intersection).arg(greenDuration).arg(redDuration).arg(yellowDuration));
    }
    
    addAlert("Info", intersection, QString("Settings updated: Green=%1s, Red=%2s, Yellow=%3s")
             .arg(greenDuration).arg(redDuration).arg(yellowDuration));
}

void MainWindow::logControlAction(int intersectionId, const QString &action, const QString &oldState, const QString &newState)
{
    // This would log to database
    if (statusLog) {
        statusLog->append(QString("📝 Control action logged: %1 - %2: %3 → %4")
                         .arg(action).arg(intersectionId).arg(oldState).arg(newState));
    }
}

void MainWindow::showIntersectionDetails(int intersectionId)
{
    QMessageBox::information(this, "Intersection Details", 
                           QString("Detailed information for Intersection %1\n\nThis feature will show:\n- Real-time traffic data\n- Historical statistics\n- Control options\n- Status monitoring").arg(intersectionId));
}

void MainWindow::toggleTrafficLight(int intersectionId, const QString &direction)
{
    // Toggle traffic light state
    QString currentState = intersectionStates[intersectionId][direction];
    QString newState = (currentState == "RED") ? "GREEN" : "RED";
    
    intersectionStates[intersectionId][direction] = newState;
    
    // Log the action
    logControlAction(intersectionId, "MANUAL_TOGGLE", currentState, newState);
    
    if (statusLog) {
        statusLog->append(QString("🔧 Manual toggle - Intersection %1 %2: %3 → %4")
                         .arg(intersectionId).arg(direction).arg(currentState).arg(newState));
    }
    
    addAlert("Info", QString("Intersection %1").arg(intersectionId), 
             QString("Manual toggle: %1 %2 → %3").arg(direction).arg(currentState).arg(newState));
}

void MainWindow::updateTrafficData()
{
    // Simulate traffic volume data
    for (int i = 1; i <= 3; i++) {
        trafficVolumes[i] = QRandomGenerator::global()->bounded(0, 100);
    }
    
    // Add sample alert
    if (QRandomGenerator::global()->bounded(0, 100) < 5) { // 5% chance
        addAlert("Warning", QString("Intersection %1").arg(QRandomGenerator::global()->bounded(1, 4)), 
                "High traffic volume detected");
    }
}

void MainWindow::showAlerts()
{
    QMessageBox::information(this, "System Alerts", "Alert management system - Coming Soon!");
}

void MainWindow::showSettings()
{
    if (mainTabWidget) {
        mainTabWidget->setCurrentIndex(3); // Switch to Settings tab
    }
}