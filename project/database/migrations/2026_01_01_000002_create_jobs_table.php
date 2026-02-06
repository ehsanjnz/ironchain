<?php

use Illuminate\Database\Capsule\Manager as DB;

/**
 * Migration for jobs queue table.
 */
return function (): void {
    if (DB::schema()->hasTable('jobs')) {
        return;
    }

    DB::schema()->create('jobs', function ($table): void {
        $table->id();
        $table->string('type');
        $table->longText('payload');
        $table->string('status')->default('pending');
        $table->timestamps();
    });
};
