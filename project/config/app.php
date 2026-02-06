<?php

/**
 * Global application configuration for the mini Telegram framework.
 */
return [
    'app_name' => env('APP_NAME', 'TelegramMiniFramework'),
    'app_env' => env('APP_ENV', 'production'),
    'app_debug' => (bool) env('APP_DEBUG', false),
    'bot_token' => env('TELEGRAM_BOT_TOKEN', ''),
    'base_url' => env('APP_URL', 'http://localhost'),
    'required_channel' => env('TELEGRAM_REQUIRED_CHANNEL', '@mychannel'),
    'database' => [
        'driver' => env('DB_CONNECTION', 'mysql'),
        'host' => env('DB_HOST', '127.0.0.1'),
        'port' => env('DB_PORT', '3306'),
        'database' => env('DB_DATABASE', 'telegram_bot'),
        'username' => env('DB_USERNAME', 'root'),
        'password' => env('DB_PASSWORD', ''),
        'charset' => 'utf8mb4',
        'collation' => 'utf8mb4_unicode_ci',
        'prefix' => '',
    ],
];
