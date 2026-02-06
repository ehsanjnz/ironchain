<?php

/**
 * Bootstrap file that wires environment variables, container bindings, and ORM.
 */

use App\Core\Container;
use App\Core\Eloquent;
use Dotenv\Dotenv;

require_once __DIR__ . '/vendor/autoload.php';

if (file_exists(__DIR__ . '/.env')) {
    Dotenv::createImmutable(__DIR__)->safeLoad();
}

if (!function_exists('env')) {
    /**
     * Read an environment variable with fallback.
     */
    function env(string $key, mixed $default = null): mixed
    {
        return $_ENV[$key] ?? $_SERVER[$key] ?? $default;
    }
}

$config = require __DIR__ . '/config/app.php';

$container = new Container();
$container->singleton('config', fn (): array => $config);

Eloquent::boot($config['database']);

return $container;
