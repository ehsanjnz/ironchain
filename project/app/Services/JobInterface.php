<?php

namespace App\Services;

/**
 * Interface all queued jobs must implement.
 */
interface JobInterface
{
    /**
     * Execute the asynchronous job logic.
     */
    public function handle(): void;
}
