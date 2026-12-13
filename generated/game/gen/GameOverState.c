/* GameOverState.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */
static As3DynSite _dx2; /* a dynamic access's site */
static As3DynSite _dx3; /* a dynamic access's site */
static As3DynSite _dx4; /* a dynamic access's site */
static As3DynSite _dx5; /* a dynamic access's site */

typedef struct GameOverState_create_env GameOverState_create_env;
struct GameOverState_create_env {
	void *up;
	GameOverState *self;
};
static const char *GameOverState_fn1(GameOverState_create_env *_penv, Any _this, Number i, const char *s);
static Any GameOverState_fn1_thunk(void *_penv, int argc, const Any *argv);

static const GameVT GameOverState_gvt = {
	.FlxBasic_destroy = (void *)FlxGroup_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)GameOverState_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxGroup_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxGroup_kill,
	.FlxState_create = (void *)GameOverState_create,
};
static const As3GcRef GameOverState_gcRefs[] = {
	{(uint16_t)offsetof(GameOverState, cameras), 0},
	{(uint16_t)offsetof(GameOverState, members), 0},
	{(uint16_t)offsetof(GameOverState, _sortIndex), 0},
};
const As3Class GameOverState_class = {
	"GameOverState", &FlxState_class, NULL,
	.gvt = &GameOverState_gvt,
	.gcRefs = GameOverState_gcRefs,
	.gcRefCount = 3,
};

GameOverState *GameOverState_new(int32_t nightsSurvived)
{
	GameOverState *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &GameOverState_class;
	self->length = NAN;
	self->nights = 0;
	GameOverState_ctor(self, nightsSurvived);
	return self;
}

void GameOverState_ctor(GameOverState *self, int32_t nightsSurvived)
{
	SUPER(FlxState_ctor((FlxState *)self));
	self->nights = nightsSurvived;
}

void GameOverState_create(GameOverState *self)
{
	FlxText *t = NULL;
	Any o = ANY_NULL;
	const char *boardID = NULL;
	Number _t1;
	uint32_t _t2;
	AS3_SELF(self);
	GameOverState_create_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = NULL;
	_env->self = self;
	t = FlxText_new(0, 10, FlxG_width, "Game Over", true);
	FlxText_set_size(t, 16);
	FlxText_set_alignment(t, "center");
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)t);
	t = (_t1 = (Number)(((int64_t)FlxG_height - 20)), _t2 = FlxG_width, FlxText_new(0, _t1, _t2, NativeText_lang("GameOverState.create#3", "click to retry"), true));
	FlxText_set_alignment(t, "center");
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)t);
	t = FlxText_new(0, 32, FlxG_width, "'Kingdom' by noio", true);
	FlxText_set_alignment(t, "center");
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)t);
	AS3_STORE_WB(const char *, AS3_NN(Stage *, FlxG_get_stage())->displayState, "normal");
	o = any_obj(Dict_of(2, "n", dyn_get_site(&_dx1, &GameOverState_class, as3_undefined_name("MochiWrapper"), "SCOREBOARD_ID"), "f", any_fn4(_env, (void *)GameOverState_fn1, GameOverState_fn1_thunk, 2)));
	boardID = any_coerce_str(dyn_callv_site(&_dx5, &GameOverState_class, o, "f", 2, (Any[]){any_num(0), any_str("")}));
	MochiScores_showLeaderboard(any_obj(Dict_of(4, "boardID", any_str(boardID), "score", any_num(self->nights), "onDisplay", any_fn(self, (void *)GameOverState_onLeaderboardDisplay), "onClose", any_fn(self, (void *)GameOverState_onLeaderboardClose))));
}

void GameOverState_onLeaderboardDisplay(GameOverState *self)
{
	AS3_SELF(self);
	Mouse_hide((Mouse *)FlxG_mouse);
	flash_ui_Mouse_show();
}

void GameOverState_onLeaderboardClose(GameOverState *self)
{
	AS3_SELF(self);
	Mouse_show((Mouse *)FlxG_mouse, NULL, 1, 0, 0);
	flash_ui_Mouse_hide();
}

void GameOverState_update(GameOverState *self)
{
	AS3_SELF(self);
	SUPER(FlxGroup_update((FlxGroup *)self));
	if (Mouse_justPressed((Mouse *)FlxG_mouse)) {
		Mouse_hide((Mouse *)FlxG_mouse);
		FlxG_switchState((FlxState *)MenuState_new());
		MochiScores_closeLeaderboard();
	}
}

void GameOverState_static_init(void)
{
}

static const char *GameOverState_fn1(GameOverState_create_env *_penv, Any _this, Number i, const char *s)
{
	(void)_penv;
	GameOverState *self = _penv->self;
	(void)self;
	if (as3_strlen(AS3_NN(const char *, s)) == 16) {
		return s;
	}
	return any_coerce_str(dyn_callv_site(&_dx2, &GameOverState_class, _this, "f", 2, (Any[]){any_num((i + 1)), any_str(AS3_CAT(as3_str_add_any(s, dyn_callv_site(&_dx4, &GameOverState_class, dyn_index_in(&GameOverState_class, dyn_get_site(&_dx3, &GameOverState_class, _this, "n"), any_num(i)), "toString", 1, (Any[]){any_num(16)}))))}));
	return NULL;
	return NULL;
}

static Any GameOverState_fn1_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	Any _this = as3_take_this();
	return any_str(GameOverState_fn1(_penv, _this, (argc > 0 ? any_to_num(argv[0]) : any_to_num(ANY_UNDEF)), (argc > 1 ? any_coerce_str(argv[1]) : any_coerce_str(ANY_UNDEF))));
}

