#include "Logger.h"

#include <stdio.h>
#include <stdarg.h>

void Log(LogLevel level, const char* message, ...)
{
	if (!message)
	{
		printf("\033[1;31mWarning: %s\033[0m\n", "Log Message Is Invalid!");
		return;
	}

	switch (level)
	{
	case LOG_MSG:
		printf("\033[97m");
		break;
	case LOG_WARN:
		printf("\033[93mWarning: ");
		break;
	case LOG_ERR:
		printf("\033[1;31mError: ");
		break;
	case LOG_CRIT:
		printf("\033[101m\033[97mCritical: ");
		break;
	}
	
	//not sure what this does exactly, but add args
	va_list args;
	va_start(args, message);
	vprintf(message, args);
	va_end(args);

	//remove all color schemes and highlighting
	printf("\033[0m\n");
}
