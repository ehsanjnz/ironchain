<?php

namespace App\Controllers;

use App\Core\Controller;
use App\Core\Request;

/**
 * Handles /start command requests.
 */
class StartController extends Controller
{
    /**
     * Respond to the start command.
     */
    public function __invoke(Request $request): void
    {
        $chatId = $request->chatId();
        if ($chatId) {
            $this->telegram->sendMessage($chatId, 'Welcome! Use /register to begin registration.');
        }
    }
}
