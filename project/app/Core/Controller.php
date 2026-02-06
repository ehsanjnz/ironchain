<?php

namespace App\Core;

use App\Services\TelegramService;

/**
 * Base controller shared by all bot controllers.
 */
abstract class Controller
{
    /**
     * Constructor for core dependencies.
     */
    public function __construct(
        protected TelegramService $telegram,
        protected Logger $logger
    ) {
    }
}
