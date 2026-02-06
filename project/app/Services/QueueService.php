<?php

namespace App\Services;

use Illuminate\Database\Capsule\Manager as DB;

/**
 * Queue service that stores jobs in DB and processes asynchronously.
 */
class QueueService
{
    /**
     * Push a job payload to queue table.
     *
     * @param array<string, mixed> $payload
     */
    public function push(string $type, array $payload): void
    {
        DB::table('jobs')->insert([
            'type' => $type,
            'payload' => json_encode($payload, JSON_UNESCAPED_UNICODE),
            'status' => 'pending',
            'created_at' => date('Y-m-d H:i:s'),
            'updated_at' => date('Y-m-d H:i:s'),
        ]);
    }

    /**
     * Process one pending job from queue.
     */
    public function work(): ?int
    {
        $job = DB::table('jobs')->where('status', 'pending')->orderBy('id')->first();
        if (!$job) {
            return null;
        }

        DB::table('jobs')->where('id', $job->id)->update([
            'status' => 'processing',
            'updated_at' => date('Y-m-d H:i:s'),
        ]);

        // Real workers can map $job->type to concrete classes implementing JobInterface.
        DB::table('jobs')->where('id', $job->id)->update([
            'status' => 'done',
            'updated_at' => date('Y-m-d H:i:s'),
        ]);

        return (int) $job->id;
    }
}
