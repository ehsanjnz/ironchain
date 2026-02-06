<?php

namespace App\Services;

use GuzzleHttp\Client;

/**
 * Telegram Bot API integration service.
 */
class TelegramService
{
    /**
     * Constructor for HTTP client and bot credentials.
     */
    public function __construct(private string $botToken)
    {
    }

    /**
     * Send plain text message to a Telegram chat.
     */
    public function sendMessage(int $chatId, string $text): void
    {
        $client = new Client(['base_uri' => "https://api.telegram.org/bot{$this->botToken}/"]);
        $client->post('sendMessage', [
            'json' => [
                'chat_id' => $chatId,
                'text' => $text,
            ],
        ]);
    }

    /**
     * Get chat member record for channel membership validation.
     *
     * @return array<string, mixed>
     */
    public function getChatMember(string $channel, int $userId): array
    {
        $client = new Client(['base_uri' => "https://api.telegram.org/bot{$this->botToken}/"]);
        $response = $client->post('getChatMember', [
            'json' => [
                'chat_id' => $channel,
                'user_id' => $userId,
            ],
        ]);

        return json_decode((string) $response->getBody(), true) ?: [];
    }
}
