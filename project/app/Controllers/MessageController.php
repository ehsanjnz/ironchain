<?php

namespace App\Controllers;

use App\Core\Controller;
use App\Core\Request;

/**
 * Handles generic fallback text messages.
 */
class MessageController extends Controller
{
    /**
     * Fallback message handler.
     */
    public function __invoke(Request $request): void
    {
        $chatId = $request->chatId();
        if ($chatId) {
            $this->telegram->sendMessage($chatId, 'Unknown command. Try /start or /register.');
        }
    }
}
