-- Traffic Control SCADA Database Schema
CREATE DATABASE IF NOT EXISTS TrafficControlDB;
USE TrafficControlDB;

-- 교차로 정보 테이블
CREATE TABLE IF NOT EXISTS intersections (
    id INT PRIMARY KEY AUTO_INCREMENT,
    name VARCHAR(100) NOT NULL,
    location VARCHAR(200),
    latitude DECIMAL(10, 8),
    longitude DECIMAL(11, 8),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- 신호등 상태 테이블
CREATE TABLE IF NOT EXISTS traffic_lights (
    id INT PRIMARY KEY AUTO_INCREMENT,
    intersection_id INT,
    direction ENUM('NORTH', 'SOUTH', 'EAST', 'WEST') NOT NULL,
    current_state ENUM('RED', 'YELLOW', 'GREEN') DEFAULT 'RED',
    state_duration INT DEFAULT 0,
    is_active BOOLEAN DEFAULT TRUE,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (intersection_id) REFERENCES intersections(id)
);

-- 교통량 센서 데이터 테이블
CREATE TABLE IF NOT EXISTS traffic_sensors (
    id INT PRIMARY KEY AUTO_INCREMENT,
    intersection_id INT,
    direction ENUM('NORTH', 'SOUTH', 'EAST', 'WEST') NOT NULL,
    vehicle_count INT DEFAULT 0,
    pedestrian_count INT DEFAULT 0,
    timestamp TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (intersection_id) REFERENCES intersections(id)
);

-- 신호 제어 로그 테이블
CREATE TABLE IF NOT EXISTS control_logs (
    id INT PRIMARY KEY AUTO_INCREMENT,
    intersection_id INT,
    action_type ENUM('AUTO', 'MANUAL', 'EMERGENCY') NOT NULL,
    old_state VARCHAR(20),
    new_state VARCHAR(20),
    duration INT,
    timestamp TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (intersection_id) REFERENCES intersections(id)
);

-- 시스템 설정 테이블
CREATE TABLE IF NOT EXISTS system_settings (
    id INT PRIMARY KEY AUTO_INCREMENT,
    setting_key VARCHAR(100) UNIQUE NOT NULL,
    setting_value TEXT,
    description TEXT,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP
);

-- 사용자 관리 테이블
CREATE TABLE IF NOT EXISTS users (
    id INT PRIMARY KEY AUTO_INCREMENT,
    username VARCHAR(50) UNIQUE NOT NULL,
    password_hash VARCHAR(255) NOT NULL,
    role ENUM('ADMIN', 'OPERATOR', 'VIEWER') DEFAULT 'VIEWER',
    full_name VARCHAR(100),
    email VARCHAR(100),
    is_active BOOLEAN DEFAULT TRUE,
    last_login TIMESTAMP NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- 시스템 알림 테이블
CREATE TABLE IF NOT EXISTS system_alerts (
    id INT PRIMARY KEY AUTO_INCREMENT,
    alert_type ENUM('INFO', 'WARNING', 'ERROR', 'EMERGENCY') NOT NULL,
    title VARCHAR(200) NOT NULL,
    message TEXT,
    intersection_id INT NULL,
    is_resolved BOOLEAN DEFAULT FALSE,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    resolved_at TIMESTAMP NULL,
    FOREIGN KEY (intersection_id) REFERENCES intersections(id)
);

-- 교통 효율성 통계 테이블
CREATE TABLE IF NOT EXISTS traffic_efficiency (
    id INT PRIMARY KEY AUTO_INCREMENT,
    intersection_id INT,
    efficiency_score DECIMAL(5,2) DEFAULT 0.00,
    average_wait_time DECIMAL(5,2) DEFAULT 0.00,
    throughput_count INT DEFAULT 0,
    timestamp TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (intersection_id) REFERENCES intersections(id)
);

-- 샘플 데이터 삽입
INSERT INTO intersections (name, location, latitude, longitude) VALUES
('Main Street & First Ave', 'Downtown Area', 37.5665, 126.9780),
('Second Street & Oak Ave', 'Residential Area', 37.5700, 126.9800),
('Third Street & Pine Ave', 'Commercial Area', 37.5750, 126.9850);

INSERT INTO traffic_lights (intersection_id, direction, current_state, state_duration, is_active) VALUES
(1, 'NORTH', 'GREEN', 30, TRUE),
(1, 'SOUTH', 'GREEN', 30, TRUE),
(1, 'EAST', 'RED', 30, TRUE),
(1, 'WEST', 'RED', 30, TRUE),
(2, 'NORTH', 'RED', 45, TRUE),
(2, 'SOUTH', 'RED', 45, TRUE),
(2, 'EAST', 'GREEN', 45, TRUE),
(2, 'WEST', 'GREEN', 45, TRUE),
(3, 'NORTH', 'RED', 60, TRUE),
(3, 'SOUTH', 'RED', 60, TRUE),
(3, 'EAST', 'RED', 60, TRUE),
(3, 'WEST', 'RED', 60, TRUE);

INSERT INTO users (username, password_hash, role, full_name, email) VALUES
('admin', '$2b$12$LQv3c1yqBWVHxkd0LHAkCOYz6TtxMQJqhN8/LeH2QZz8QZz8QZz8Q', 'ADMIN', 'System Administrator', 'admin@trafficcontrol.com'),
('operator1', '$2b$12$LQv3c1yqBWVHxkd0LHAkCOYz6TtxMQJqhN8/LeH2QZz8QZz8QZz8Q', 'OPERATOR', 'Traffic Operator 1', 'operator1@trafficcontrol.com'),
('viewer1', '$2b$12$LQv3c1yqBWVHxkd0LHAkCOYz6TtxMQJqhN8/LeH2QZz8QZz8QZz8Q', 'VIEWER', 'Traffic Viewer 1', 'viewer1@trafficcontrol.com');

INSERT INTO system_settings (setting_key, setting_value, description) VALUES
('default_green_duration', '30', '기본 녹색 신호 지속 시간(초)'),
('default_red_duration', '30', '기본 빨간색 신호 지속 시간(초)'),
('yellow_duration', '3', '노란색 신호 지속 시간(초)'),
('emergency_mode', 'false', '비상 모드 활성화 여부'),
('auto_mode', 'true', '자동 제어 모드 활성화 여부'),
('max_vehicle_count', '100', '최대 차량 수 임계값'),
('efficiency_threshold', '80', '효율성 점수 임계값'),
('alert_retention_days', '30', '알림 보관 일수');

-- 샘플 센서 데이터
INSERT INTO traffic_sensors (intersection_id, direction, vehicle_count, pedestrian_count) VALUES
(1, 'NORTH', 15, 3),
(1, 'SOUTH', 12, 2),
(1, 'EAST', 8, 1),
(1, 'WEST', 10, 4),
(2, 'NORTH', 20, 5),
(2, 'SOUTH', 18, 3),
(2, 'EAST', 25, 6),
(2, 'WEST', 22, 4),
(3, 'NORTH', 5, 1),
(3, 'SOUTH', 7, 2),
(3, 'EAST', 3, 0),
(3, 'WEST', 4, 1);

-- 샘플 효율성 데이터
INSERT INTO traffic_efficiency (intersection_id, efficiency_score, average_wait_time, throughput_count) VALUES
(1, 85.5, 12.3, 45),
(2, 78.2, 18.7, 85),
(3, 92.1, 8.9, 19);

-- 샘플 알림 데이터
INSERT INTO system_alerts (alert_type, title, message, intersection_id) VALUES
('INFO', 'System Started', 'Traffic Control SCADA System has been started successfully', NULL),
('WARNING', 'High Traffic Volume', 'Traffic volume exceeds normal levels at Main Street intersection', 1),
('INFO', 'Maintenance Scheduled', 'Scheduled maintenance for Second Street intersection tomorrow', 2);