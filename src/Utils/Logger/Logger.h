#ifndef LOGGER_H
#define LOGGER_H

#include <fstream>
#include <mutex>
#include <string>
#include <source_location>

namespace Utils
{

enum class LogLevel
{
	DEBUG,
	INFO,
	WARN,
	ERROR, 
};

class Logger
{
public:

	/*!
	* @brief Gets the singleton instance.
	*/
	static Logger& getInstance();

	/*!
	* @brief Sets the minimum log level for console output.
	* @param level Minimum level (e.g., LogLevel::WARN suppresses DEBUG and INFO)
	*/
	void setConsoleLevel(LogLevel level);

	/*!
	* @brief		Opens (or creates) the history log file.
	* @param   baseName	filename Path the history file (default: "history.log").
	* @return		True if the file was successfully opened.
	*/
	bool openHistoryFile(const std::string& filePath = "./history/history.log");

	/*!
	* @brief		Log a message to console (if level >= consoleLevel open the file).
	* @param level		Severity level.
	* @param message	The log message.
	* @param toFile		If true, also write to the history file (default: false)
	*/
	void log(LogLevel level, const std::string& message, bool toFile = false,
	  		const std::source_location& loc = std::source_location::current());

	/*!
	* @brief 		Records a structured history entry (seed, parameters. etc.) to the log file.
	* @param entry		A pre-formatted string (e.g., JSON-like) to be written as a history record.
	*/
	void recordHistory(const std::string& entry);

	// Convenience Methods
	void debug(const std::string& msg, bool toFile = false,
	  		const std::source_location& loc = std::source_location::current());
	void info (const std::string& msg, bool toFile = true,
	  		const std::source_location& loc = std::source_location::current());
	void warn (const std::string& msg, bool toFile = true,
	  		const std::source_location& loc = std::source_location::current());
	void error(const std::string& msg, bool toFile = true,
	  		const std::source_location& loc = std::source_location::current());

	Logger(const Logger&) = delete;
	Logger& operator=(const Logger&) = delete;

private:
	Logger();
	~Logger();

	std::string getTimestamp() const;
	std::string levelToString(LogLevel level) const;

	LogLevel _consoleLevel;
	std::ofstream _historyFile;
	std::mutex _mutex;

};


} // namespace Utils


#endif



