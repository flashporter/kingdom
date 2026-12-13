/* CameraTarget.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT CameraTarget_gvt = {
	.FlxBasic_destroy = (void *)FlxObject_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)CameraTarget_update,
	.FlxBasic_postUpdate = (void *)FlxObject_postUpdate,
	.FlxBasic_draw = (void *)CameraTarget_draw,
	.FlxBasic_drawDebug = (void *)FlxObject_drawDebug,
	.FlxBasic_kill = (void *)FlxBasic_kill,
	.FlxObject_overlaps = (void *)FlxObject_overlaps,
	.FlxObject_overlapsAt = (void *)FlxObject_overlapsAt,
	.FlxObject_overlapsPoint = (void *)FlxObject_overlapsPoint,
	.FlxObject_onScreen = (void *)FlxObject_onScreen,
	.FlxObject_reset = (void *)FlxObject_reset,
	.FlxObject_hurt = (void *)FlxObject_hurt,
};
static const As3GcRef CameraTarget_gcRefs[] = {
	{(uint16_t)offsetof(CameraTarget, cameras), 0},
	{(uint16_t)offsetof(CameraTarget, velocity), 0},
	{(uint16_t)offsetof(CameraTarget, acceleration), 0},
	{(uint16_t)offsetof(CameraTarget, drag), 0},
	{(uint16_t)offsetof(CameraTarget, maxVelocity), 0},
	{(uint16_t)offsetof(CameraTarget, scrollFactor), 0},
	{(uint16_t)offsetof(CameraTarget, _point), 0},
	{(uint16_t)offsetof(CameraTarget, _rect), 0},
	{(uint16_t)offsetof(CameraTarget, last), 0},
	{(uint16_t)offsetof(CameraTarget, path), 0},
	{(uint16_t)offsetof(CameraTarget, speed), 0},
	{(uint16_t)offsetof(CameraTarget, maxSpeed), 0},
	{(uint16_t)offsetof(CameraTarget, offset), 0},
	{(uint16_t)offsetof(CameraTarget, _target), 0},
};
const As3Class CameraTarget_class = {
	"CameraTarget", &FlxObject_class, (void *(*)(void))CameraTarget_new,
	.gvt = &CameraTarget_gvt,
	.gcRefs = CameraTarget_gcRefs,
	.gcRefCount = 14,
};

CameraTarget *CameraTarget_new(void)
{
	if (!CameraTarget_inited)
		CameraTarget_static_init();
	CameraTarget *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &CameraTarget_class;
	self->x = NAN;
	self->y = NAN;
	self->width = NAN;
	self->height = NAN;
	self->mass = NAN;
	self->elasticity = NAN;
	self->angle = NAN;
	self->angularVelocity = NAN;
	self->angularAcceleration = NAN;
	self->angularDrag = NAN;
	self->maxAngular = NAN;
	self->_flickerTimer = NAN;
	self->health = NAN;
	self->pathSpeed = NAN;
	self->pathAngle = NAN;
	self->lead = 48;
	self->_targetX = NAN;
	self->_targetY = NAN;
	CameraTarget_ctor(self);
	return self;
}

void CameraTarget_ctor(CameraTarget *self)
{
	AS3_STORE_FIELD(FlxPoint *, self, self->speed, FlxPoint_new(0.1, 0.1));
	AS3_STORE_FIELD(FlxPoint *, self, self->maxSpeed, FlxPoint_new(20, 20));
	AS3_STORE_FIELD(FlxPoint *, self, self->offset, FlxPoint_new(0, 0));
	SUPER(FlxObject_ctor((FlxObject *)self, 0, 0, 1, 1));
}

void CameraTarget_set_target(CameraTarget *self, FlxSprite *object)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(FlxSprite *, self, self->_target, object);
}

FlxSprite *CameraTarget_get_target(CameraTarget *self)
{
	AS3_SELF(self);
	return self->_target;
	return NULL;
}

/**
 * Snap location to target object immediatly, i.e. no tweening
 */
void CameraTarget_snap(CameraTarget *self)
{
	AS3_SELF(self);
	self->x = ((AS3_NN(FlxSprite *, self->_target)->x + ((Number)(AS3_NN(FlxSprite *, self->_target)->width) / 2)) + AS3_NN(FlxPoint *, self->offset)->x);
	self->y = ((AS3_NN(FlxSprite *, self->_target)->y + ((Number)(AS3_NN(FlxSprite *, self->_target)->height) / 2)) + AS3_NN(FlxPoint *, self->offset)->y);
}

void CameraTarget_update(CameraTarget *self)
{
	AS3_SELF(self);
	if (self->_target == NULL) {
		return;
	}
	/* Basic target position */
	self->_targetX = ((AS3_NN(FlxSprite *, self->_target)->x + ((Number)(AS3_NN(FlxSprite *, self->_target)->width) / 2)) + AS3_NN(FlxPoint *, self->offset)->x);
	self->_targetY = ((AS3_NN(FlxSprite *, self->_target)->y + ((Number)(AS3_NN(FlxSprite *, self->_target)->height) / 2)) + AS3_NN(FlxPoint *, self->offset)->y);
	/* Incorporate the lead */
	if (FlxSprite_get_facing(self->_target) == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_RIGHT))) {
		self->_targetX += self->lead;
	} else if (FlxSprite_get_facing(self->_target) == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_LEFT))) {
		self->_targetX -= self->lead;
	} else if (FlxSprite_get_facing(self->_target) == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_UP))) {
		self->_targetY -= self->lead;
	} else if (FlxSprite_get_facing(self->_target) == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_DOWN))) {
		self->_targetY += self->lead;
	}
	/* Compute relative movement */
	self->_targetX = (((self->_targetX - self->x)) * AS3_NN(FlxPoint *, self->speed)->x);
	self->_targetY = (((self->_targetY - self->y)) * AS3_NN(FlxPoint *, self->speed)->y);
	/* Cap the speeds */
	if (self->_targetX >= 1.0) {
		self->x += Math_min(AS3_NN(FlxPoint *, self->maxSpeed)->x, self->_targetX);
	} else if (self->_targetX <= (-1.0)) {
		self->x += Math_max((-(AS3_NN(FlxPoint *, self->maxSpeed)->x)), self->_targetX);
	}
	if (self->_targetY >= 1.0) {
		self->y += Math_min(AS3_NN(FlxPoint *, self->maxSpeed)->y, self->_targetY);
	} else if (self->_targetY <= 1.0) {
		self->y += Math_max((-(AS3_NN(FlxPoint *, self->maxSpeed)->y)), self->_targetY);
	}
}

void CameraTarget_draw(CameraTarget *self)
{
	AS3_SELF(self);
}

bool CameraTarget_inited;
void CameraTarget_static_init(void)
{
	if (CameraTarget_inited)
		return;
	CameraTarget_inited = true;
	FlxObject_static_init();
}
