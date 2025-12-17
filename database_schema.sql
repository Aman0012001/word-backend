-- Word Tracker Database Schema
-- MySQL 5.7+ / MariaDB 10.2+

-- Create database
CREATE DATABASE IF NOT EXISTS word_tracker CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
USE word_tracker;

-- Users table
CREATE TABLE IF NOT EXISTS users (
    id INT AUTO_INCREMENT PRIMARY KEY,
    username VARCHAR(100) NOT NULL,
    email VARCHAR(255) UNIQUE NOT NULL,
    password_hash VARCHAR(255) NOT NULL,
    bio TEXT,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    INDEX idx_email (email),
    INDEX idx_created (created_at)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- Challenges table
CREATE TABLE IF NOT EXISTS challenges (
    id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(255) NOT NULL,
    description TEXT,
    goal_type VARCHAR(50) DEFAULT 'word_count',
    goal_amount INT NOT NULL,
    start_date DATE NOT NULL,
    end_date DATE NOT NULL,
    is_public BOOLEAN DEFAULT TRUE,
    is_active BOOLEAN DEFAULT TRUE,
    creator_id INT NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    FOREIGN KEY (creator_id) REFERENCES users(id) ON DELETE CASCADE,
    INDEX idx_active (is_active),
    INDEX idx_public (is_public),
    INDEX idx_dates (start_date, end_date),
    INDEX idx_creator (creator_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- User challenges (join table)
CREATE TABLE IF NOT EXISTS user_challenges (
    id INT AUTO_INCREMENT PRIMARY KEY,
    user_id INT NOT NULL,
    challenge_id INT NOT NULL,
    progress INT DEFAULT 0,
    joined_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE CASCADE,
    FOREIGN KEY (challenge_id) REFERENCES challenges(id) ON DELETE CASCADE,
    UNIQUE KEY unique_user_challenge (user_id, challenge_id),
    INDEX idx_user (user_id),
    INDEX idx_challenge (challenge_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- Community posts table
CREATE TABLE IF NOT EXISTS community_posts (
    id INT AUTO_INCREMENT PRIMARY KEY,
    user_id INT NOT NULL,
    title VARCHAR(255) NOT NULL,
    content TEXT,
    likes INT DEFAULT 0,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE CASCADE,
    INDEX idx_user (user_id),
    INDEX idx_created (created_at DESC)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- Notifications table
CREATE TABLE IF NOT EXISTS notifications (
    id INT AUTO_INCREMENT PRIMARY KEY,
    user_id INT NOT NULL,
    type VARCHAR(50) NOT NULL,
    message TEXT NOT NULL,
    is_read BOOLEAN DEFAULT FALSE,
    link VARCHAR(255),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE CASCADE,
    INDEX idx_user_unread (user_id, is_read),
    INDEX idx_created (created_at DESC)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- Insert demo data

-- Demo user (password: demo123)
INSERT INTO users (username, email, password_hash, bio) VALUES
('Demo User', 'demo@wordtracker.com', '$argon2id$v=19$m=65536,t=2,p=1$somesalthere$hashgoeshere', 'Demo user for testing');

-- Get the demo user ID
SET @demo_user_id = LAST_INSERT_ID();

-- Demo challenges
INSERT INTO challenges (name, description, goal_type, goal_amount, start_date, end_date, is_public, is_active, creator_id) VALUES
('NaNoWriMo 2025', 'Write 50,000 words in 30 days', 'word_count', 50000, '2025-01-01', '2025-01-31', TRUE, TRUE, @demo_user_id),
('30-Day Writing Sprint', 'Build a consistent writing habit', 'word_count', 30000, '2025-01-01', '2025-01-30', TRUE, TRUE, @demo_user_id),
('Weekly Word Count Challenge', 'Write 10,000 words per week', 'word_count', 10000, '2025-01-01', '2025-01-07', TRUE, TRUE, @demo_user_id),
('100k Words in 3 Months', 'Long-term writing goal', 'word_count', 100000, '2025-01-01', '2025-03-31', TRUE, TRUE, @demo_user_id),
('Daily Writing Habit Builder', 'Write every day for 30 days', 'word_count', 15000, '2025-01-01', '2025-01-30', TRUE, TRUE, @demo_user_id);

-- Demo community posts
INSERT INTO community_posts (user_id, title, content, likes) VALUES
(@demo_user_id, 'Just hit 50k words!', 'So excited to have reached this milestone. Keep writing everyone!', 42),
(@demo_user_id, 'Tips for overcoming writer''s block', 'Here are my top 5 tips for getting unstuck...', 28),
(@demo_user_id, 'My writing routine', 'I write every morning from 6-8 AM. What''s your routine?', 35),
(@demo_user_id, 'Finished my first draft!', 'After 6 months, I finally completed my first draft. Now for editing...', 56),
(@demo_user_id, 'Looking for beta readers', 'Anyone interested in reading my sci-fi novel?', 19);

-- Demo notifications
INSERT INTO notifications (user_id, type, message, is_read, link) VALUES
(@demo_user_id, 'achievement', 'You reached 10,000 words!', FALSE, '/dashboard'),
(@demo_user_id, 'reminder', 'Daily writing goal completed', TRUE, '/dashboard'),
(@demo_user_id, 'social', 'New comment on your post', FALSE, '/community'),
(@demo_user_id, 'update', 'Challenge deadline approaching', FALSE, '/challenges'),
(@demo_user_id, 'achievement', 'Milestone: 30-day streak!', TRUE, '/dashboard');

-- Display summary
SELECT 'Database setup complete!' as Status;
SELECT COUNT(*) as user_count FROM users;
SELECT COUNT(*) as challenge_count FROM challenges;
SELECT COUNT(*) as post_count FROM community_posts;
SELECT COUNT(*) as notification_count FROM notifications;
