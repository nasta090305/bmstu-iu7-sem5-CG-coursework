#pragma once
#include <queue>
#include <thread>
#include <mutex>
#include <atomic>
#include <concepts>
#include <functional>
#include <ranges>
#include <vector>

#include "utils.hpp"

using task_t = std::function<void()>;

template<std::invocable _task = task_t>
class task_group
{
public:
	using result_type = _function_traits<_task>::return_type;
	using args_tuple = _function_traits<_task>::args_tuple;
public:
	
	template<std::invocable F, typename ...Args>
	inline size_t push_task(F &&func, Args&&... args)
	{
		return push_task(std::function<void(Args...)>{[_func = func](Args&&... _args) {
			_func.operator()(_args...);
			}}, std::forward<Args>(args)...
		);
	}

	template<typename R, typename ...F_types, typename ...Args>
	inline size_t push_task(R(*func)(F_types...), Args&&... args)
	{
		return push_task(std::function<R(F_types...)>{func}, args...);
	}

	template<typename R, typename ...F_types, typename ...Args>
	inline size_t push_task(std::function<R(F_types...)> &&func, Args&&... args)
	{
		m_tasks.push_back(
			[_func = std::move(func), _args = std::make_tuple(std::forward<Args>(args)...)]() mutable {
				std::apply(_func, std::move(_args));
			}
		);
		return 0;
	}

	template <typename ...Args>
		//requires std::is_same_v<_function_traits<_task>::args_tuple, std::tuple<Args...>>
	result_type operator()(Args&&... args) const
	{
		std::ranges::for_each(m_tasks, [](const auto &task) {task(); });
		/*for (const auto &task : m_tasks)
			std::invoke(task, args...);*/
		return;
	};

	void reserve(size_t n)
	{
		m_tasks.reserve(n);
	}

	void clear()
	{
		m_tasks.clear();
	}

	constexpr size_t size() const noexcept
	{
		return m_tasks.size();
	}

protected:
	std::vector<_task> m_tasks;
};

template<std::invocable _task=task_t, size_t batch_size=50>
class fthread_pool
{
public:
	fthread_pool() = delete;
	fthread_pool(size_t n_threads)
	{
		m_size = n_threads;
		m_threads.reserve(n_threads);
		m_group.reserve(batch_size);
		for (const auto i : std::ranges::iota_view{ 0ull, n_threads })
			m_threads.emplace_back(&fthread_pool::_run, this);
	}

	constexpr inline size_t n_threads() const noexcept
	{
		return m_size;
	}

	// functor
	template<typename F, typename ...Args>
	constexpr inline size_t batch_add_task(F &&func, Args&&... args)
	{
		return batch_add_task(std::function<void(Args...)>{[_func = std::move(func)](Args&&... _args) {
			_func.operator()(std::move(_args)...);
			}}, std::forward<Args>(args)...
		);
	}

	// function pointer
	template<typename R, typename ...F_types, typename ...Args>
	constexpr inline size_t batch_add_task(R(*func)(F_types...), Args&&... args)
	{
		return batch_add_task(std::function<R(F_types...)>{func}, std::forward<Args>(args)...);
	}

	// std::function
	template<typename R, typename ...F_types, typename ...Args>
	constexpr inline size_t batch_add_task(std::function<R(F_types...)> &&func, Args&&... args)
	{
		m_group.push_task(std::move(func), std::forward<Args>(args)...);
		if (m_group.size() >= batch_size)
		{
			add_task(m_group);
			m_group.clear();
		}
		return 0;
	}

	constexpr inline bool batch_run()
	{
		if (m_group.size() == 0)
			return false;
		add_task(m_group);
		m_group.clear();
		return true;
	}

	// functor
	template<typename F, typename ...Args>
	constexpr inline size_t add_task(F&& func, Args&&... args)
	{
		return add_task(std::function<void(Args...)>{[_func = std::move(func)](Args&&... _args) {
			_func.operator()(std::move(_args)...);
			}}, std::forward<Args>(args)...
		);
	}

	// function pointer
	template<typename R, typename ...F_types, typename ...Args>
	constexpr inline size_t add_task(R(*func)(F_types...), Args&&... args)
	{
		return add_task(std::function<R(F_types...)>{func}, std::forward<Args>(args)...);
	}

	// std::function
	template<typename R, typename ...F_types, typename ...Args>
	constexpr inline size_t add_task(std::function<R(F_types...)> &&func, Args&&... args)
	{
		{
			std::lock_guard<std::mutex> lock{ m_mutex };
			m_jobs.push(
				[_func=std::move(func), _args=std::make_tuple(std::forward<Args>(args)...)]() mutable {
					std::apply(_func, std::move(_args));
				}
			);
		}
		m_tasks_cv.notify_one();
		return 0;
	}

	void wait_all()
	{
		std::unique_lock<std::mutex> lock{ m_mutex };
		m_wait_cv.wait(lock, [this]() {return m_jobs.empty(); });
	}

	bool is_done(size_t task_id) const
	{
		std::unique_lock<std::mutex> lock{ m_mutex };
		return m_jobs.empty();
	}

	~fthread_pool()
	{
		m_quit = true;
		m_tasks_cv.notify_all();
	}
private:
	void _run()
	{
		while (!m_quit)
		{
			std::unique_lock<std::mutex> lock{m_mutex};
			if (m_jobs.empty())
				m_tasks_cv.wait(lock, [this]() {return !m_jobs.empty() || m_quit; });
			if (m_quit)
				return;
			const auto task = std::move(m_jobs.front());
			m_jobs.pop();
			lock.unlock();

			std::invoke(task);
			m_wait_cv.notify_one();
		}
	}
private:
	size_t m_size{};
	task_group<_task> m_group;
	std::vector<std::jthread> m_threads;
	std::queue<_task> m_jobs;
	
	std::atomic<bool> m_quit{false};

	mutable std::mutex m_mutex;
	std::condition_variable m_tasks_cv;
	std::condition_variable m_wait_cv;
};
