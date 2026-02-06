<?php

namespace App\Core;

/**
 * Lightweight file logger for info and error entries.
 */
class Logger
{
    /**
     * Constructor with log file destination.
     */
    public function __construct(private string $filePath)
    {
    }

    /**
     * Write informational message.
     *
     * @param array<string, mixed> $context
     */
    public function info(string $message, array $context = []): void
    {
        $this->write('INFO', $message, $context);
    }

    /**
     * Write error message.
     *
     * @param array<string, mixed> $context
     */
    public function error(string $message, array $context = []): void
    {
        $this->write('ERROR', $message, $context);
    }

    /**
     * Persist log line into storage.
     *
     * @param array<string, mixed> $context
     */
    private function write(string $level, string $message, array $context): void
    {
        $line = sprintf(
            "[%s] %s: %s %s%s",
            date('Y-m-d H:i:s'),
            $level,
            $message,
            json_encode($context, JSON_UNESCAPED_UNICODE),
            PHP_EOL
        );

        file_put_contents($this->filePath, $line, FILE_APPEND);
    }
}
