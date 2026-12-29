/*
 * Context.h
 *
 * Created: 15.05.2016 18:29:17
 *  Author: pasia
 */ 


#ifndef CONTEXT_H_
#define CONTEXT_H_

#include "Configuration.h"
#include "State.h"
#include "../Drivers/MCP23017/MCP23017.h"
#include "../Drivers/MAX6951/MAX6951.h"
#include "../Drivers/PCF8583/PCF8583.h"
#include "../Drivers/FM24CL64B/FM24CL64B.h"

struct Context
{
	MCP23017*      expander;
	MAX6951*       led;
	PCF8583*       rtc;
	FM24CL64B*     fram;
	Configuration* conf;
	State*         state;	
};



#endif /* CONTEXT_H_ */
