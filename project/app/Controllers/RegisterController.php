<?php

namespace App\Controllers;

use App\Core\Controller;
use App\Core\Request;
use App\Models\User;

/**
 * Handles state-machine driven registration flow.
 */
class RegisterController extends Controller
{
    /**
     * Entry point for /register command.
     */
    public function start(Request $request): void
    {
        $chatId = $request->chatId();
        $userId = $request->userId();

        if (!$chatId || !$userId) {
            return;
        }

        User::updateOrCreate(
            ['telegram_id' => $userId],
            [
                'username' => $request->all()['message']['from']['username'] ?? null,
                'first_name' => $request->all()['message']['from']['first_name'] ?? null,
                'last_name' => $request->all()['message']['from']['last_name'] ?? null,
                'state' => 'awaiting_phone',
                'is_registered' => false,
            ]
        );

        $this->telegram->sendMessage($chatId, 'Please send your phone number.');
    }

    /**
     * Continue state-machine registration by incoming text.
     */
    public function handleState(Request $request): void
    {
        $chatId = $request->chatId();
        $userId = $request->userId();
        $text = $request->text();

        if (!$chatId || !$userId || !$text) {
            return;
        }

        $user = User::where('telegram_id', $userId)->first();
        if (!$user) {
            $this->telegram->sendMessage($chatId, 'Use /register first.');
            return;
        }

        if ($user->state === 'awaiting_phone') {
            $user->phone = $text;
            $user->state = 'registered';
            $user->is_registered = true;
            $user->save();
            $this->telegram->sendMessage($chatId, 'Registration complete.');
            return;
        }

        $this->telegram->sendMessage($chatId, 'You are already registered.');
    }
}
