<?php

namespace App\Core;

use Illuminate\Container\Container as IlluminateContainer;
use Illuminate\Database\Capsule\Manager as Capsule;
use Illuminate\Events\Dispatcher;

/**
 * Bootstrapper for Illuminate Database (Eloquent ORM).
 */
class Eloquent
{
    /**
     * Configure and boot Eloquent.
     *
     * @param array<string, mixed> $config
     */
    public static function boot(array $config): void
    {
        $capsule = new Capsule();
        $capsule->addConnection($config);
        $capsule->setEventDispatcher(new Dispatcher(new IlluminateContainer()));
        $capsule->setAsGlobal();
        $capsule->bootEloquent();
    }
}
