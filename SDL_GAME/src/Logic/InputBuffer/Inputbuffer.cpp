#include "Inputbuffer.h"

Inputbuffer::Inputbuffer() : out {false}
{
}

Inputbuffer::~Inputbuffer()
{
}

void Inputbuffer::newinput(bool* toAdd)
{
	buffer.emplaceInQ(toAdd);
}

bool* Inputbuffer::operator*() 
{
	for (int i{}; i < INPUTBUFFERSIZE; i++) {
		for (int j{}; j < NINPUTS; j++) {
			if (i == 0) {
				out[j] = false;
			}
			out[j] = (out[j]) || ((buffer[i])[j]);
		}
	}

	return out;
}