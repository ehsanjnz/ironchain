<?php

namespace App\Core;

use App\Services\MembershipService;

/**
 * Command router for Telegram updates.
 */
class Router
{
    /** @var array<string, callable> */
    private array $routes = [];

    /**
     * Constructor for membership middleware and logger.
     */
    public function __construct(
        private MembershipService $membershipService,
        private Logger $logger
    ) {
    }

    /**
     * Register a command route callback.
     */
    public function command(string $command, callable $handler): void
    {
        $this->routes[$command] = $handler;
    }

    /**
     * Dispatch update request into matching command handler.
     */
    public function dispatch(Request $request): void
    {
        $userId = $request->userId();
        $chatId = $request->chatId();
        $text = trim((string) $request->text());

        if (!$userId || !$chatId) {
            $this->logger->error('Invalid update payload', $request->all());
            return;
        }

        if (!$this->membershipService->isMember($userId)) {
            $this->membershipService->sendMembershipWarning($chatId);
            return;
        }

        if (isset($this->routes[$text])) {
            ($this->routes[$text])($request);
            return;
        }

        if (isset($this->routes['*'])) {
            ($this->routes['*'])($request);
        }
    }
}
