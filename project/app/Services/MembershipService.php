<?php

namespace App\Services;

/**
 * Membership guard service for required channel enforcement.
 */
class MembershipService
{
    /**
     * Constructor for Telegram API integration and required channel.
     */
    public function __construct(
        private TelegramService $telegram,
        private string $requiredChannel
    ) {
    }

    /**
     * Check if user is member of required channel.
     */
    public function isMember(int $userId): bool
    {
        $result = $this->telegram->getChatMember($this->requiredChannel, $userId);
        $status = $result['result']['status'] ?? 'left';

        return in_array($status, ['member', 'administrator', 'creator'], true);
    }

    /**
     * Send warning message about required channel membership.
     */
    public function sendMembershipWarning(int $chatId): void
    {
        $this->telegram->sendMessage(
            $chatId,
            "Please join {$this->requiredChannel} before using bot commands."
        );
    }
}
