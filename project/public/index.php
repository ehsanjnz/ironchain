<?php

/**
 * Telegram webhook entrypoint.
 */

use App\Controllers\MessageController;
use App\Controllers\RegisterController;
use App\Controllers\StartController;
use App\Core\Logger;
use App\Core\Request;
use App\Core\Router;
use App\Plugins\Weather\WeatherController;
use App\Services\MembershipService;
use App\Services\TelegramService;

$container = require dirname(__DIR__) . '/bootstrap.php';
$config = $container->get('config');

$logger = new Logger(dirname(__DIR__) . '/storage/logs/app.log');
$telegram = new TelegramService($config['bot_token']);
$membership = new MembershipService($telegram, $config['required_channel']);
$router = new Router($membership, $logger);

$startController = new StartController($telegram, $logger);
$registerController = new RegisterController($telegram, $logger);
$messageController = new MessageController($telegram, $logger);
$weatherController = new WeatherController($telegram, $logger);
$weatherConfig = require dirname(__DIR__) . '/app/Plugins/Weather/Config.php';

$router->command('/start', fn (Request $request) => $startController($request));
$router->command('/register', fn (Request $request) => $registerController->start($request));
$router->command($weatherConfig['command'], fn (Request $request) => $weatherController($request));
$router->command('*', function (Request $request) use ($registerController, $messageController): void {
    $text = (string) $request->text();
    if ($text !== '' && !str_starts_with($text, '/')) {
        $registerController->handleState($request);
        return;
    }

    $messageController($request);
});

$request = Request::capture();
$router->dispatch($request);

echo 'OK';
