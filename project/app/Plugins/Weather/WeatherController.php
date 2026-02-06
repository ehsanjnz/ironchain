<?php

namespace App\Plugins\Weather;

use App\Core\Controller;
use App\Core\Request;

/**
 * Example plugin controller responding to /weather command.
 */
class WeatherController extends Controller
{
    /**
     * Send a mock weather response.
     */
    public function __invoke(Request $request): void
    {
        $chatId = $request->chatId();
        if ($chatId) {
            $this->telegram->sendMessage($chatId, 'Weather plugin says: Sunny, 24°C.');
        }
    }
}
