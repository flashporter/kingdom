/* flash/system/Capabilities.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

bool Capabilities_avHardwareDisable = true;
const char *Capabilities_cpuArchitecture = "ARM";
bool Capabilities_hasAccessibility = false;
bool Capabilities_hasAudio = true;
bool Capabilities_hasMP3 = false;
bool Capabilities_hasStreamingAudio = false;
bool Capabilities_hasIME = false;
bool Capabilities_isDebugger = false;
bool Capabilities_isEmbeddedInAcrobat = false;
const char *Capabilities_language = "en";
bool Capabilities_localFileReadDisable = false;
const char *Capabilities_manufacturer = "as2c 3DS";
const char *Capabilities_os = "3DS";
Number Capabilities_pixelAspectRatio = 1;
const char *Capabilities_playerType = "StandAlone";
const char *Capabilities_screenColor = "color";
Number Capabilities_screenDPI = 132;
Number Capabilities_screenResolutionX = 400;
Number Capabilities_screenResolutionY = 240;
bool Capabilities_supports32BitProcesses = false;
bool Capabilities_supports64BitProcesses = false;
const char *Capabilities_touchscreenType = "stylus";
const char *Capabilities_version = "3DS 11,0,0,0";

const As3Class Capabilities_class = {
	"Capabilities", NULL, (void *(*)(void))Capabilities_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

Capabilities *Capabilities_new(void)
{
	Capabilities *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Capabilities_class;
	Capabilities_fields((Capabilities *)self);
	Capabilities_ctor(self);
	return self;
}

void Capabilities_ctor(Capabilities *self)
{
}

bool Capabilities_hasMultiChannelAudio(const char *type)
{
	return false;
	return false;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Capabilities_fields(Capabilities *self)
{
}

void Capabilities_static_init(void)
{
}
