#include "seraphic_phoenix_am.h"

int main()
{
	// just some useless code to test amalgamation full process

	uint8_t buffer[256] = {0};

	ring_buffer rb;

	sp_rb_setup(&rb,buffer,256);

	SP_TRACE_MSG("Amalgamation version %s",sp_version());

	SP_TRACE_MSG("%s terminated",__FILE__);

	return 0;
}
