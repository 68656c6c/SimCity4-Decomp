// flags: o1
// The destructor of the service pointer to the web system: releases it, ignoring exceptions.
#include "cIGZWWWSystem.h"
#include "models/RZSysServPtr.h"

#pragma code_seg(".text$008FA96D")
template <>
cRZSysServPtrGame<cIGZWWWSystem, 0x449b1912, 0x449b1939>::~cRZSysServPtrGame()
{
	if (srv)
	{
		try
		{
			srv->Release();
		}
		catch (...)
		{
		}
	}
}
#pragma code_seg()
