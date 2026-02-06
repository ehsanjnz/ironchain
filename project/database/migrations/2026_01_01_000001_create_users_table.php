<?php

use Illuminate\Database\Capsule\Manager as DB;

/**
 * Migration for users table.
 */
return function (): void {
    if (DB::schema()->hasTable('users')) {
        return;
    }

    DB::schema()->create('users', function ($table): void {
        $table->id();
        $table->unsignedBigInteger('telegram_id')->unique();
        $table->string('username')->nullable();
        $table->string('first_name')->nullable();
        $table->string('last_name')->nullable();
        $table->string('state')->default('new');
        $table->string('phone')->nullable();
        $table->boolean('is_registered')->default(false);
        $table->timestamps();
    });
};
