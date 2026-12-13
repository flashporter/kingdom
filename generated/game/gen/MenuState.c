/* MenuState.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char MenuState_TitleImg[] = "/assets/gfx/title.png";
const char MenuState_NoioImg[] = "/assets/gfx/outline_noio.png";
const char MenuState_PezImg[] = "/assets/gfx/outline_pez.png";
static const GameVT MenuState_gvt = {
	.FlxBasic_destroy = (void *)FlxGroup_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)MenuState_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxGroup_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxGroup_kill,
	.FlxState_create = (void *)MenuState_create,
};
static const As3GcRef MenuState_gcRefs[] = {
	{(uint16_t)offsetof(MenuState, cameras), 0},
	{(uint16_t)offsetof(MenuState, members), 0},
	{(uint16_t)offsetof(MenuState, _sortIndex), 0},
	{(uint16_t)offsetof(MenuState, noioHighlight), 0},
	{(uint16_t)offsetof(MenuState, pezHighlight), 0},
};
const As3Class MenuState_class = {
	"MenuState", &FlxState_class, (void *(*)(void))MenuState_new,
	.gvt = &MenuState_gvt,
	.gcRefs = MenuState_gcRefs,
	.gcRefCount = 5,
};

MenuState *MenuState_new(void)
{
	MenuState *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &MenuState_class;
	self->length = NAN;
	MenuState_ctor(self);
	return self;
}

void MenuState_ctor(MenuState *self)
{
	SUPER(FlxState_ctor((FlxState *)self));
}

void MenuState_create(MenuState *self)
{
	FlxText *t = NULL;
	AS3_SELF(self);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)FlxSprite_new(0, 0, MenuState_TitleImg));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxSprite *, self, self->noioHighlight, FlxSprite_new(228, 123, MenuState_NoioImg))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxSprite *, self, self->pezHighlight, FlxSprite_new(258, 123, MenuState_PezImg))));
	AS3_NN(FlxSprite *, self->noioHighlight)->width = 30;
	AS3_NN(FlxSprite *, self->noioHighlight)->visible = false;
	AS3_NN(FlxSprite *, self->pezHighlight)->visible = false;
	t = FlxText_new(0, 0, 100, king_VERSION, true);
	FlxText_set_alignment(t, "left");
	FlxSprite_set_alpha((FlxSprite *)t, 0.24);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)t);
	Mouse_show((Mouse *)FlxG_mouse, NULL, 1, 0, 0);
}

void MenuState_update(MenuState *self)
{
	AS3_SELF(self);
	SUPER(FlxGroup_update((FlxGroup *)self));
	if ((((AS3_NN(Mouse *, FlxG_mouse)->x > AS3_NN(FlxSprite *, self->noioHighlight)->x) && (AS3_NN(Mouse *, FlxG_mouse)->x < (AS3_NN(FlxSprite *, self->noioHighlight)->x + AS3_NN(FlxSprite *, self->noioHighlight)->width))) && (AS3_NN(Mouse *, FlxG_mouse)->y > AS3_NN(FlxSprite *, self->noioHighlight)->y)) && (AS3_NN(Mouse *, FlxG_mouse)->y < (AS3_NN(FlxSprite *, self->noioHighlight)->y + AS3_NN(FlxSprite *, self->noioHighlight)->height))) {
		AS3_NN(FlxSprite *, self->noioHighlight)->visible = true;
		if (Mouse_justPressed((Mouse *)FlxG_mouse)) {
			FlxU_openURL("http://www.noio.nl");
		}
	} else {
		AS3_NN(FlxSprite *, self->noioHighlight)->visible = false;
	}
	if ((((AS3_NN(Mouse *, FlxG_mouse)->x > AS3_NN(FlxSprite *, self->pezHighlight)->x) && (AS3_NN(Mouse *, FlxG_mouse)->x < (AS3_NN(FlxSprite *, self->pezHighlight)->x + AS3_NN(FlxSprite *, self->pezHighlight)->width))) && (AS3_NN(Mouse *, FlxG_mouse)->y > AS3_NN(FlxSprite *, self->pezHighlight)->y)) && (AS3_NN(Mouse *, FlxG_mouse)->y < (AS3_NN(FlxSprite *, self->pezHighlight)->y + AS3_NN(FlxSprite *, self->pezHighlight)->height))) {
		AS3_NN(FlxSprite *, self->pezHighlight)->visible = true;
		if (Mouse_justPressed((Mouse *)FlxG_mouse)) {
			FlxU_openURL("http://soundcloud.com/pez_pez");
		}
	} else {
		AS3_NN(FlxSprite *, self->pezHighlight)->visible = false;
	}
	if ((!(AS3_NN(FlxSprite *, self->noioHighlight)->visible) && !(AS3_NN(FlxSprite *, self->pezHighlight)->visible)) && Mouse_justPressed((Mouse *)FlxG_mouse)) {
		Mouse_hide((Mouse *)FlxG_mouse);
		FlxG_switchState((FlxState *)PlayState_new(NULL));
	}
}

void MenuState_static_init(void)
{
}
