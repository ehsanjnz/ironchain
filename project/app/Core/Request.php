<?php

namespace App\Core;

/**
 * Wrapper around Telegram webhook payload.
 */
class Request
{
    /**
     * Constructor with raw update payload.
     *
     * @param array<string, mixed> $update
     */
    public function __construct(private array $update)
    {
    }

    /**
     * Build request object from PHP input stream.
     */
    public static function capture(): self
    {
        $raw = file_get_contents('php://input') ?: '{}';
        $payload = json_decode($raw, true) ?: [];

        return new self($payload);
    }

    /**
     * Get full update payload.
     *
     * @return array<string, mixed>
     */
    public function all(): array
    {
        return $this->update;
    }

    /**
     * Extract chat id from message or callback query.
     */
    public function chatId(): ?int
    {
        return $this->update['message']['chat']['id']
            ?? $this->update['callback_query']['message']['chat']['id']
            ?? null;
    }

    /**
     * Extract Telegram user id from payload.
     */
    public function userId(): ?int
    {
        return $this->update['message']['from']['id']
            ?? $this->update['callback_query']['from']['id']
            ?? null;
    }

    /**
     * Extract text message content.
     */
    public function text(): ?string
    {
        return $this->update['message']['text'] ?? null;
    }
}
