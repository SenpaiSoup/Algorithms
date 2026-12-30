#pragma once
#include <memory>
#include <string>
#include <iostream>
#include <chrono>
#include <filesystem>
#include "LogLevel.h"

namespace Core
{
	class Logger
	{
	public:
		static Logger* Instance();
		static Logger* Instance(const std::filesystem::path& _Path);
		const void SetPattern(const std::string& _Pattern) const;
		const void SetLevel(LogLevel _Level);

	protected:
		Logger();
		Logger(const std::filesystem::path& _Path);
		~Logger();
		Logger(const Logger&) = delete;
		Logger(const Logger&&) = delete;
		Logger& operator= (const Logger&) = delete;

	private:
		static Logger* m_Instance;
		class LoggerImpl;
		std::unique_ptr<LoggerImpl> m_Impl;

	private:
		const void InfoImpl(const std::string& message) const;
		const void WarnImpl(const std::string& message) const;
		const void ErrorImpl(const std::string& message) const;
		const void CriticalImpl(const std::string& message) const;

	public:
		template<typename... Args>
		void Info(std::format_string<Args...> fmt, Args&&... args)
		{
			InfoImpl(std::format(fmt, std::forward<Args>(args)...));
		}

		template<typename... Args>
		void Warn(std::format_string<Args...> fmt, Args&&... args)
		{
			WarnImpl(std::format(fmt, std::forward<Args>(args)...));
		}

		template<typename... Args>
		void Error(std::format_string<Args...> fmt, Args&&... args)
		{
			ErrorImpl(std::format(fmt, std::forward<Args>(args)...));
		}

		template<typename... Args>
		void Critical(std::format_string<Args...> fmt, Args&&... args)
		{
			CriticalImpl(std::format(fmt, std::forward<Args>(args)...));
		}
	};
}

#define LOG_INFO(...)		{Core::Logger::Instance()->Info(__VA_ARGS__);};
#define LOG_WARN(...)		{Core::Logger::Instance()->Warn(__VA_ARGS__);};
#define LOG_ERROR(...)		{Core::Logger::Instance()->Error(__VA_ARGS__);};
#define LOG_CRITICAL(...)	{Core::Logger::Instance()->Critical(__VA_ARGS__);};