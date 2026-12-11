#pragma once

/// <summary>
/// Readable value for all the different types of logging that can be done. Messages are for general output. Warnings are meant to be more alerting messages, but the application can still run fine. Errors are issues that should be seriously considered, application may still be able to run but probably should shut down. Critical logs are reserved for detremental issues that the program can't recover from and definitely needs to be investigated.
/// </summary>
typedef enum LogLevel {
	LOG_MSG = 0,
	LOG_WARN,
	LOG_ERR,
	LOG_CRIT
} LogLevel;

/// <summary>
/// Checks to ensures the message exists, if not print a warning. Filters by the LogLevel provided and prints console templates that change text visuals. Finally adds in the formatted argument values and prints the whole message. 
/// </summary>
/// <param name="level">The severity of the log needing to be reported.</param>
/// <param name="message">The message needing to be logged to the console.</param>
/// <param name="...">All variadic arguments needing to be printed via C's formatting.</param>
void Log(LogLevel level, const char* message, ...);
