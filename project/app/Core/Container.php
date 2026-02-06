<?php

namespace App\Core;

/**
 * Minimal dependency injection container.
 */
class Container
{
    /** @var array<string, callable|mixed> */
    private array $bindings = [];

    /** @var array<string, mixed> */
    private array $singletons = [];

    /**
     * Register a factory binding.
     */
    public function bind(string $id, callable $resolver): void
    {
        $this->bindings[$id] = $resolver;
    }

    /**
     * Register a singleton binding.
     */
    public function singleton(string $id, callable $resolver): void
    {
        $this->singletons[$id] = $resolver;
    }

    /**
     * Resolve an entry by identifier.
     */
    public function get(string $id): mixed
    {
        if (isset($this->singletons[$id])) {
            if (is_callable($this->singletons[$id])) {
                $this->singletons[$id] = $this->singletons[$id]();
            }
            return $this->singletons[$id];
        }

        if (isset($this->bindings[$id])) {
            return $this->bindings[$id]();
        }

        throw new \RuntimeException("Container binding [{$id}] not found.");
    }
}
