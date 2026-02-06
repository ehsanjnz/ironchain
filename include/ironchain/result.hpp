#pragma once

#include <optional>
#include <string>
#include <utility>

namespace ironchain {

template <typename T>
class Result {
public:
    static Result<T> ok(T value) {
        return Result<T>(std::move(value), std::nullopt);
    }

    static Result<T> err(std::string error) {
        return Result<T>(std::nullopt, std::move(error));
    }

    [[nodiscard]] bool isOk() const {
        return value_.has_value();
    }

    [[nodiscard]] bool isErr() const {
        return !isOk();
    }

    [[nodiscard]] const T& value() const {
        return value_.value();
    }

    [[nodiscard]] T& value() {
        return value_.value();
    }

    [[nodiscard]] const std::string& error() const {
        return error_.value();
    }

private:
    explicit Result(std::optional<T> value, std::optional<std::string> error)
        : value_(std::move(value)),
          error_(std::move(error)) {
    }

    std::optional<T> value_;
    std::optional<std::string> error_;
};

template <>
class Result<void> {
public:
    static Result<void> ok() {
        return Result<void>(true, std::nullopt);
    }

    static Result<void> err(std::string error) {
        return Result<void>(false, std::move(error));
    }

    [[nodiscard]] bool isOk() const {
        return ok_;
    }

    [[nodiscard]] bool isErr() const {
        return !ok_;
    }

    [[nodiscard]] const std::string& error() const {
        return error_.value();
    }

private:
    explicit Result(bool ok, std::optional<std::string> error)
        : ok_(ok),
          error_(std::move(error)) {
    }

    bool ok_;
    std::optional<std::string> error_;
};

} // namespace ironchain
