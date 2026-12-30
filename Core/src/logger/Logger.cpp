#include "Logger.h"

//spdlog headers
#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

namespace Core
{
	//--------------------------------
	//			LoggerImpl 
	//--------------------------------

	class Logger::LoggerImpl
	{
	public:
		LoggerImpl();
		LoggerImpl(const std::filesystem::path& _Path);
		const void SetPattern(const std::string& _Pattern) const;
		const void SetLevel(LogLevel _Level);
		const void InfoImpl(const std::string& _Message) const;
		const void WarnImpl(const std::string& _Message) const;
		const void ErrorImpl(const std::string& _Message) const;
		const void CriticalImpl(const std::string& _Message) const;
	private:
		friend Logger;
		std::string m_LogFolder;
		std::shared_ptr<spdlog::sinks::basic_file_sink_mt> m_FileSink;
		std::shared_ptr<spdlog::sinks::stdout_color_sink_mt> m_ConsoleSink;
	};

	Logger::LoggerImpl::LoggerImpl()
	{

	}

	Logger::LoggerImpl::LoggerImpl(const std::filesystem::path& _Path)
		: m_LogFolder(_Path.string())
	{
		std::filesystem::create_directories(m_LogFolder);
		m_ConsoleSink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
		m_ConsoleSink->set_level(spdlog::level::info);

		m_FileSink = std::make_shared<spdlog::sinks::basic_file_sink_mt>((std::filesystem::path(m_LogFolder) / "latest.log").string(), false);;
		m_FileSink->set_level(spdlog::level::info);

		std::vector<spdlog::sink_ptr> sinks{ m_ConsoleSink, m_FileSink };

		auto logger = std::make_shared<spdlog::logger>("Main", sinks.begin(), sinks.end());

		logger->set_level(spdlog::level::info);

		spdlog::set_default_logger(logger);
		spdlog::flush_every(std::chrono::seconds(5));
	}

	const void Logger::LoggerImpl::SetPattern(const std::string& _Pattern) const
	{
		try
		{
			spdlog::set_pattern(_Pattern);
		}
		catch (const std::exception& e)
		{
			std::cout << "Log pattern set failed: " << e.what() << std::endl;
		}
	}

	const void Logger::LoggerImpl::SetLevel(LogLevel _Level)
	{
		spdlog::set_level(spdlog::level::level_enum(_Level));
	}

	const void Logger::LoggerImpl::InfoImpl(const std::string& _Message) const
	{
		spdlog::info(_Message);
	}

	const void Logger::LoggerImpl::WarnImpl(const std::string& _Message) const
	{
		spdlog::warn(_Message);
	}

	const void Logger::LoggerImpl::ErrorImpl(const std::string& _Message) const
	{
		spdlog::error(_Message);
	}

	const void Logger::LoggerImpl::CriticalImpl(const std::string& _Message) const
	{
		spdlog::critical(_Message);
	}

	//--------------------------------
	//			Logger.cpp
	//--------------------------------
	Logger* Logger::m_Instance = nullptr;

	Logger* Logger::Instance()
	{
		return m_Instance;
	}

	Logger* Logger::Instance(const std::filesystem::path& _Path)
	{
		if (m_Instance == nullptr)
		{
			m_Instance = new Logger(_Path);
		};
		return m_Instance;
	}

	const void Logger::SetPattern(const std::string& _Pattern) const
	{
		m_Impl->SetPattern(_Pattern);
	}

	const void Logger::SetLevel(LogLevel _Level)
	{
		m_Impl->SetLevel(_Level);
	}

	Logger::Logger()
	{
		m_Impl = std::make_unique<LoggerImpl>();
	}

	Logger::Logger(const std::filesystem::path& _Path)
	{
		m_Impl = std::make_unique<LoggerImpl>(_Path);
	}

	Logger::~Logger()
	{
	}
	const void Logger::InfoImpl(const std::string& _Message) const
	{
		m_Impl->InfoImpl(_Message);
	}
	const void Logger::WarnImpl(const std::string& _Message) const
	{
		m_Impl->WarnImpl(_Message);
	}
	const void Logger::ErrorImpl(const std::string& _Message) const
	{
		m_Impl->ErrorImpl(_Message);
	}
	const void Logger::CriticalImpl(const std::string& _Message) const
	{
		m_Impl->CriticalImpl(_Message);
	}
}