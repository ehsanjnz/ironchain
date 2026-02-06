<?php

namespace App\Models;

use Illuminate\Database\Eloquent\Model;

/**
 * User model representing Telegram bot users.
 */
class User extends Model
{
    /**
     * The table associated with the model.
     *
     * @var string
     */
    protected $table = 'users';

    /**
     * The attributes that are mass assignable.
     *
     * @var array<int, string>
     */
    protected $fillable = [
        'telegram_id',
        'username',
        'first_name',
        'last_name',
        'state',
        'phone',
        'is_registered',
    ];
}
