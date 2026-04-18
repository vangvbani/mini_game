#include"logger.h"

#include <filesystem>
#include <chrono>
#include <mutex>
#include <ctime>
#include <iostream>
#include <iomanip>

namespace Utils
{

Logger& Logger::getInstance()
{
	static Logger instance;
	return instance;
}

Logger::Logger() : _consoleLevel(LogLevel::INFO)
{

}

Logger::~Logger()
{
	if (_historyFile.is_open())
		_historyFile.close();
}

void Logger::setConsoleLevel(LogLevel level)
{
	std::lock_guard<std::mutex> lock(_mutex);
	_consoleLevel = level;
}

bool Logger::openHistoryFile(const std::string& filePath)
{
	std::filesystem::path path(filePath);
	std::string dir = path.parent_path().string();
	std::string filename = path.filename().string();

	if (!dir.empty() && !std::filesystem::exists(dir))
	{
		std::cout << "create the history dir!\n";
		std::filesystem::create_directories(dir);
	}

	auto now = std::chrono::system_clock::now();
	auto time = std::chrono::system_clock::to_time_t(now);

	std::stringstream ss;
	ss << std::put_time(std::localtime(&time), "%Y%m%d_") << filename;
	// 例如 "20260418_history.log"

	std::filesystem::path fullPath = dir.empty() ? ss.str() : (std::filesystem::path(dir) / ss.str());

	_historyFile.open(fullPath, std::ios::out | std::ios::app);
	return _historyFile.is_open();
}

void Logger::log(LogLevel level, const std::string& message, bool toFile,
		 	const std::source_location& loc)
{
	std::lock_guard<std::mutex> lock(_mutex);

	if (level >= _consoleLevel)
	{
		std::ostream& out = (level >= LogLevel::ERROR) ? std::cerr : std::cout;

		out << "[" << loc.file_name() << ": " << loc.line() << "]\n"
		    << "[" << getTimestamp() << "] "
		    << "[" << levelToString(level) << "] "
		    << message << std::endl;
	}

	if (toFile && _historyFile.is_open())
	{
		_historyFile << "[" << loc.file_name() << ": " << loc.line() << "]\n"
			     << "[" << getTimestamp() << "] "
			     << "[" << levelToString(level) << "] "
			     << message << std::endl;
	}
}

void Logger::recordHistory(const std::string& entry)
{
	std::lock_guard<std::mutex> lock(_mutex);
	if (_historyFile.is_open())
	{
		_historyFile << entry << std::endl;
		_historyFile.flush();
	}
}

void Logger::debug(const std::string& msg, bool toFile,
		   const std::source_location& loc) { log(LogLevel::DEBUG, msg, toFile, loc); }

void Logger::info (const std::string& msg, bool toFile,
		   const std::source_location& loc) { log(LogLevel::INFO , msg, toFile, loc); }

void Logger::warn (const std::string& msg, bool toFile,
		   const std::source_location& loc) { log(LogLevel::WARN , msg, toFile, loc); }

void Logger::error(const std::string& msg, bool toFile,
		   const std::source_location& loc) { log(LogLevel::ERROR, msg, toFile, loc); }

std::string Logger::getTimestamp() const
{
	auto now	= std::chrono::system_clock::now();
	auto time	= std::chrono::system_clock::to_time_t(now);
	auto ms 	= std::chrono::duration_cast<std::chrono::milliseconds>(
				now.time_since_epoch()) % 1000;

	std::stringstream ss;
	ss << std::put_time(std::localtime(&time), "%Y-%m%d %H:%M:%S");
	ss << '.' << std::setfill('0') << std::setw(3) << ms.count();

	return ss.str();
	
}

std::string Logger::levelToString(LogLevel level) const
{
	switch (level)
	{
		case LogLevel::DEBUG:	return "[DEBUG]  ";
		case LogLevel::INFO:	return "[INFO]   ";
		case LogLevel::WARN:	return "[WARN]   ";
		case LogLevel::ERROR:	return "[ERROR]  ";
		default:		return "[UNKNOWN]";
	}
}


}// namespace Utils

