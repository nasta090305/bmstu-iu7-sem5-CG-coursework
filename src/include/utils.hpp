#pragma once
#include <iostream>
#include <functional>
#include <string>
#include <ranges>
#include <vector>
#include <memory>
#include <tuple>
// #include "matrix.hpp"

template<typename>
struct _function_traits;

template<typename R, typename... Args>
struct _function_traits<R(*)(Args...)> {
	using return_type = R;
	using args_tuple = std::tuple<Args...>;

	static constexpr size_t arity = sizeof...(Args);
};

template<typename R, typename... Args>
struct _function_traits<std::function<R(Args...)>> {
	using return_type = R;
	using args_tuple = std::tuple<Args...>;

	static constexpr size_t arity = sizeof...(Args);
};

static inline uint64_t time_now() {
    return duration_cast<std::chrono::microseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}

namespace utils
{

// void pretty_print(const std::wstring_view &s1, const std::wstring_view &s2, const Matrix2DPtr &matrix);

static constexpr std::wstring random_string(size_t length)
{
	std::wstring result(length, '0');
	for (size_t i = 0; i < length; i++)
		result[i] = (rand() % (L'z' - L'a')) + L'a';
	return result;
}

template<typename T>
static constexpr std::shared_ptr<std::vector<T>> random_vector(size_t length)
{
	std::shared_ptr<std::vector<T>> result = std::make_shared<std::vector<T>>(length, 0);
	for (size_t i = 0; i < length; i++)
		result->at(i) = (rand() % (length + 1)) + 1;
	return result;
}

template<typename T>
static constexpr std::shared_ptr<std::vector<T>> iota_vector(size_t length)
{
	std::shared_ptr<std::vector<T>> result = std::make_shared<std::vector<T>>(length, 0);
	for (size_t i = 0; i < length; i++)
		result->at(i) = i;
	return result;
}

static constexpr auto stepped_iota(auto start, auto end, auto step) {
	return std::ranges::views::iota(0, (end - start + step - 1) / step) |
		std::ranges::views::transform([=](auto x) { return x * step + start; });
}

template<class TupType, size_t... I>
void print(const TupType &_tup, std::index_sequence<I...>)
{
	std::cout << "(";
	(..., (std::cout << (I == 0 ? "" : ", ") << std::get<I>(_tup)));
	std::cout << ")\n";
}

template<class... T>
void print(const std::tuple<T...> &_tup)
{
	print(_tup, std::make_index_sequence<sizeof...(T)>());
}

}