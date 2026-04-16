#ifndef TAREA2_CORE_NUMERIC_H
#define TAREA2_CORE_NUMERIC_H

#include <concepts>
#include <iterator>
#include <type_traits>
#include <cstddef>
#include <utility>

namespace core_numeric {



template <typename C>
concept Iterable = requires(C c) {
    std::begin(c);
    std::end(c);
};

template <typename T>
concept Addable = requires(T a, T b) {
    { a + b } -> std::same_as<T>;
};

template <typename T>
concept Divisible = requires(T a, std::size_t n) {
    { a / n } -> std::same_as<T>;
};


template <typename T>
concept Comparable = requires(T a, T b) {
    { a > b } -> std::convertible_to<bool>;
};

template <typename T>
concept Subtractable = requires(T a, T b) {
    { a - b } -> std::same_as<T>;
};

template <typename T>
concept Multipliable = requires(T a, T b) {
    { a * b } -> std::same_as<T>;
};

template <typename T>
concept VarianceComputable =
    Addable<T> &&
    Subtractable<T> &&
    Multipliable<T> &&
    Divisible<T>;



template <Iterable C>
requires Addable<typename C::value_type>
auto sum(const C& container) {
    using T = typename C::value_type;
    T result{};

    for (const auto& value : container) {
        if constexpr (std::is_integral_v<T>) {
            result = result + value;
        } else {
            result = result + value;
        }
    }

    return result;
}



template <Iterable C>
requires Addable<typename C::value_type> &&
         Divisible<typename C::value_type>
auto mean(const C& container) {
    using T = typename C::value_type;

    auto count = static_cast<std::size_t>(
        std::distance(std::begin(container), std::end(container))
    );

    if (count == 0) {
        return T{};
    }

    return sum(container) / count;
}



template <Iterable C>
requires VarianceComputable<typename C::value_type>
auto variance(const C& container) {
    using T = typename C::value_type;

    auto count = static_cast<std::size_t>(
        std::distance(std::begin(container), std::end(container))
    );

    if (count == 0) {
        return T{};
    }

    T m = mean(container);
    T result{};

    for (const auto& value : container) {
        T diff = value - m;
        result = result + (diff * diff);
    }

    return result / count;
}



template <Iterable C>
requires Comparable<typename C::value_type>
auto max(const C& container) {
    using T = typename C::value_type;

    auto it = std::begin(container);
    auto end_it = std::end(container);

    if (it == end_it) {
        return T{};
    }

    T max_value = *it;
    ++it;

    for (; it != end_it; ++it) {
        if (*it > max_value) {
            max_value = *it;
        }
    }

    return max_value;
}



template <Iterable C, typename Func>
requires requires(typename C::value_type x, Func f) {
    { f(x) };
} &&
Addable<decltype(std::declval<Func>()(std::declval<typename C::value_type>()))>
auto transform_reduce(const C& container, Func f) {
    using R = decltype(f(*std::begin(container)));
    R result{};

    for (const auto& value : container) {
        result = result + f(value);
    }

    return result;
}


template <typename... Args>
requires (sizeof...(Args) > 0) &&
         Addable<std::common_type_t<Args...>>
auto sum_variadic(Args... args) {
    using Common = std::common_type_t<Args...>;
    return (static_cast<Common>(args) + ...);
}

template <typename... Args>
requires (sizeof...(Args) > 0) &&
         Addable<std::common_type_t<Args...>> &&
         Divisible<std::common_type_t<Args...>>
auto mean_variadic(Args... args) {
    using Common = std::common_type_t<Args...>;
    Common total = (static_cast<Common>(args) + ...);
    return total / sizeof...(Args);
}

template <typename... Args>
requires (sizeof...(Args) > 0)
auto variance_variadic(Args... args) {
    using Common = std::common_type_t<Args...>;

    static_assert(
        VarianceComputable<Common>,
        "variance_variadic requiere un tipo sumable, restable, multiplicable y divisible"
    );

    Common m = mean_variadic(static_cast<Common>(args)...);
    Common result =
        (((static_cast<Common>(args) - m) * (static_cast<Common>(args) - m)) + ...);

    return result / sizeof...(Args);
}

template <typename T, typename... Args>
requires Comparable<std::common_type_t<T, Args...>>
auto max_variadic(T first, Args... args) {
    using Common = std::common_type_t<T, Args...>;
    Common max_value = static_cast<Common>(first);

    ((max_value = (static_cast<Common>(args) > max_value
        ? static_cast<Common>(args)
        : max_value)), ...);

    return max_value;
}

} // namespace core_numeric

#endif // TAREA2_CORE_NUMERIC_H