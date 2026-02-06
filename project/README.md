# Telegram Mini Framework (PHP 8+)

A Laravel-inspired Telegram bot framework with Eloquent ORM, webhook routing, channel membership middleware, plugin support, and DB-backed queue worker.

## Quick start

1. `cd project`
2. `composer install`
3. `cp .env.example .env`
4. Configure DB and Telegram bot token in `.env`
5. `php artisan migrate`
6. Point Telegram webhook to `public/index.php`

## Commands

- `php artisan migrate`
- `php artisan queue:work`
- `php artisan queue:push-demo`

## cPanel/Linux notes

- Set document root to `project/public`
- Ensure `storage/logs` is writable
- Keep `artisan` executable for CLI cron jobs/workers
