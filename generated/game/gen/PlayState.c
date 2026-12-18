/* PlayState.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */
static As3DynSite _dx2; /* a dynamic access's site */
static As3DynSite _dx3; /* a dynamic access's site */
static As3DynSite _dx4; /* a dynamic access's site */

const char PlayState_font[] = "assets/04b03.ttf";
const char PlayState_LevelCity[] = "/assets/levels/compiled/fields.oel";
const char PlayState_TilesImg[] = "/assets/gfx/tiles.png";
const char PlayState_SkylineHillsImg[] = "/assets/gfx/skyline_hills.png";
const char PlayState_SkylineTreesImg[] = "/assets/gfx/skyline_trees.png";
const char PlayState_HillImg[] = "/assets/gfx/hill.png";
const char PlayState_HitSound[] = "/assets/sound/hit.mp3";
const char PlayState_HitbigSound[] = "/assets/sound/hitbig.mp3";
const char PlayState_CicadaSound[] = "/assets/sound/cicada.mp3";
const char PlayState_OwlsSound[] = "/assets/sound/owls.mp3";
const char PlayState_BirdsSound[] = "/assets/sound/birds.mp3";
const char PlayState_MusicNight1[] = "/assets/music/night1.mp3";
const char PlayState_MusicNight2[] = "/assets/music/night2.mp3";
const char PlayState_MusicNight3[] = "/assets/music/night3.mp3";
const char PlayState_MusicNight4[] = "/assets/music/night4.mp3";
const char PlayState_MusicNight5[] = "/assets/music/night5.mp3";
const char PlayState_MusicDay1[] = "/assets/music/day1.mp3";
const char PlayState_MusicDay2[] = "/assets/music/day2.mp3";
const char PlayState_MusicDay3[] = "/assets/music/day3.mp3";
const char PlayState_MusicDay4[] = "/assets/music/day4.mp3";
const char PlayState_MusicDay5[] = "/assets/music/day5.mp3";
bool PlayState_CHEATS = false;
bool PlayState_WEATHERCONTROLS = false;
int32_t PlayState_GAME_WIDTH = 3840;
int32_t PlayState_MIN_KINGDOM_WIDTH = 200;
int32_t PlayState_MAX_BUNNIES = 50;
Number PlayState_MIN_BUNNY_SPAWNTIME = 6.0;
Number PlayState_MIN_TROLL_SPAWNTIME = 1.0;
Number PlayState_TROLL_WALL_DAMAGE = 2.0;
Number PlayState_TEXT_MAX_ALPHA = 0.7;
Number PlayState_TEXT_READ_SPEED = 0.20;
Number PlayState_TEXT_MIN_TIME = 6;

static const GameVT PlayState_gvt = {
	.FlxBasic_destroy = (void *)FlxGroup_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)PlayState_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)PlayState_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxGroup_kill,
	.FlxState_create = (void *)PlayState_create,
};
static const As3GcRef PlayState_gcRefs[] = {
	{(uint16_t)offsetof(PlayState, cameras), 0},
	{(uint16_t)offsetof(PlayState, members), 0},
	{(uint16_t)offsetof(PlayState, _sortIndex), 0},
	{(uint16_t)offsetof(PlayState, sky), 0},
	{(uint16_t)offsetof(PlayState, sunmoon), 0},
	{(uint16_t)offsetof(PlayState, backdropFar), 0},
	{(uint16_t)offsetof(PlayState, backdropClose), 0},
	{(uint16_t)offsetof(PlayState, backdrop), 0},
	{(uint16_t)offsetof(PlayState, haze), 0},
	{(uint16_t)offsetof(PlayState, player), 0},
	{(uint16_t)offsetof(PlayState, bunnies), 0},
	{(uint16_t)offsetof(PlayState, farmland), 0},
	{(uint16_t)offsetof(PlayState, coins), 0},
	{(uint16_t)offsetof(PlayState, beggars), 0},
	{(uint16_t)offsetof(PlayState, characters), 0},
	{(uint16_t)offsetof(PlayState, trolls), 0},
	{(uint16_t)offsetof(PlayState, trollsNoCollide), 0},
	{(uint16_t)offsetof(PlayState, gibs), 0},
	{(uint16_t)offsetof(PlayState, indicators), 0},
	{(uint16_t)offsetof(PlayState, walls), 0},
	{(uint16_t)offsetof(PlayState, level), 0},
	{(uint16_t)offsetof(PlayState, archers), 0},
	{(uint16_t)offsetof(PlayState, objects), 0},
	{(uint16_t)offsetof(PlayState, shops), 0},
	{(uint16_t)offsetof(PlayState, floor_), 0},
	{(uint16_t)offsetof(PlayState, farmlands), 0},
	{(uint16_t)offsetof(PlayState, props), 0},
	{(uint16_t)offsetof(PlayState, lights), 0},
	{(uint16_t)offsetof(PlayState, darkness), 0},
	{(uint16_t)offsetof(PlayState, water), 0},
	{(uint16_t)offsetof(PlayState, arrows), 0},
	{(uint16_t)offsetof(PlayState, fx), 0},
	{(uint16_t)offsetof(PlayState, fog), 0},
	{(uint16_t)offsetof(PlayState, text), 0},
	{(uint16_t)offsetof(PlayState, centerText), 0},
	{(uint16_t)offsetof(PlayState, sack), 0},
	{(uint16_t)offsetof(PlayState, noise), 0},
	{(uint16_t)offsetof(PlayState, weather), 0},
	{(uint16_t)offsetof(PlayState, castle), 0},
	{(uint16_t)offsetof(PlayState, minimap), 0},
	{(uint16_t)offsetof(PlayState, weatherInput), 0},
	{(uint16_t)offsetof(PlayState, trollsToSpawn), 0},
	{(uint16_t)offsetof(PlayState, day), 0},
	{(uint16_t)offsetof(PlayState, grassTiles), 0},
	{(uint16_t)offsetof(PlayState, savedProgress), 0},
	{(uint16_t)offsetof(PlayState, restoreProgress), 0},
	{(uint16_t)offsetof(PlayState, textQueue), 0},
	{(uint16_t)offsetof(PlayState, cameraTarget), 0},
	{(uint16_t)offsetof(PlayState, music), 0},
	{(uint16_t)offsetof(PlayState, cicada), 0},
	{(uint16_t)offsetof(PlayState, owls), 0},
	{(uint16_t)offsetof(PlayState, birds), 0},
	{(uint16_t)offsetof(PlayState, PHASES), 0},
	{(uint16_t)offsetof(PlayState, PHASES_CYCLE), 0},
};
const As3Class PlayState_class = {
	"PlayState", &FlxState_class, NULL,
	.gvt = &PlayState_gvt,
	.gcRefs = PlayState_gcRefs,
	.gcRefCount = 54,
};

PlayState *PlayState_new(const char *progress)
{
	if (!PlayState_inited)
		PlayState_static_init();
	PlayState *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &PlayState_class;
	self->length = NAN;
	self->groundHeight = 132;
	self->phase = 0;
	self->phasesPaused = false;
	self->timeToNextPhase = 0;
	self->bunnySpawnTimer = 0.0;
	self->trollSpawnTimer = 0.0;
	self->minBeggars = 0;
	self->retreatDelay = 0;
	self->gameover = false;
	self->trollHealth = 1;
	self->trollMaxSpeed = 20;
	self->trollJumpHeight = 20;
	self->trollJumpiness = 30;
	self->trollConfusion = 30;
	self->trollBig = false;
	self->reachedVillage = false;
	self->recruitedCitizen = false;
	self->boughtItem = false;
	self->buyBowAdvice = false;
	self->buyScytheAdvice = false;
	self->expandedKingdomAdvice = false;
	self->horseAdvice = false;
	self->outOfGoldAdvice = false;
	AS3_STORE_FIELD(const char *, self, self->savedProgress, NULL);
	AS3_STORE_FIELD(const char *, self, self->restoreProgress, NULL);
	self->textTimeout = 0;
	self->cameraTimeout = 0;
	AS3_STORE_FIELD(FlxSound *, self, self->music, NULL);
	AS3_STORE_FIELD(FlxSound *, self, self->cicada, NULL);
	AS3_STORE_FIELD(FlxSound *, self, self->owls, NULL);
	AS3_STORE_FIELD(FlxSound *, self, self->birds, NULL);
	self->cheatNoTrolls = false;
	self->untouchable = false;
	PlayState_ctor(self, progress);
	return self;
}

void PlayState_ctor(PlayState *self, const char *progress)
{
	self->kingdomLeft = (Number)(((int64_t)1920 - 200));
	self->kingdomRight = (Number)(((int64_t)1920 + 200));
	AS3_STORE_FIELD(As3List *, self, self->trollsToSpawn, List_new());
	AS3_STORE_FIELD(MochiDigits *, self, self->day, MochiDigits_new(0, 0));
	AS3_STORE_FIELD(As3List *, self, self->textQueue, List_new());
	AS3_STORE_FIELD(As3List *, self, self->PHASES, LIST(any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_FOGGY)), any_num(10), any_obj(NULL), any_fn(self, (void *)PlayState_phaseFirst), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAWN)), any_num(25), any_obj(NULL), any_fn(self, (void *)PlayState_daybreak), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_SUNNY)), any_num(30), any_obj(NULL), any_obj(NULL), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_EVENING)), any_num(20), any_obj(NULL), any_obj(NULL), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_NIGHT)), any_num(20), any_obj(NULL), any_fn(self, (void *)PlayState_phaseBeforeNightOne), any_classref(PlayState_MusicNight2))), any_obj(LIST(any_obj(NULL), any_num(50), any_obj(NULL), any_fn(self, (void *)PlayState_phaseNightOne), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAWNLIGHTPINK)), any_num(20), any_obj(NULL), any_fn(self, (void *)PlayState_daybreak), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAYWINDYCLEAR)), any_num(30), any_obj(NULL), any_obj(NULL), any_classref(PlayState_MusicDay1))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DUSKYELLOW)), any_num(20), any_obj(NULL), any_obj(NULL), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_EVENINGORANGE)), any_num(20), any_obj(NULL), any_obj(NULL), any_classref(PlayState_MusicNight3))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_NIGHTGREEN)), any_num(60), any_num(30), any_fn(self, (void *)PlayState_phaseNightTwo), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAWNGREY)), any_num(20), any_obj(NULL), any_fn(self, (void *)PlayState_daybreak), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAYBLEAK)), any_num(50), any_obj(NULL), any_obj(NULL), any_classref(PlayState_MusicDay2))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DUSKWARM)), any_num(20), any_obj(NULL), any_obj(NULL), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_EVENINGBLACK)), any_num(20), any_obj(NULL), any_obj(NULL), any_classref(PlayState_MusicNight4))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_NIGHTDARK)), any_num(60), any_num(30), any_fn(self, (void *)PlayState_phaseNightThree), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAWNBLEAK)), any_num(20), any_obj(NULL), any_fn(self, (void *)PlayState_daybreak), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAYSOFT)), any_num(40), any_obj(NULL), any_obj(NULL), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_EVENINGMONOTONE)), any_num(30), any_obj(NULL), any_obj(NULL), any_classref(PlayState_MusicNight5))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_NIGHTSUPERDARK)), any_num(65), any_num(30), any_fn(self, (void *)PlayState_phaseNightFour), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAWNLIGHTPINK)), any_num(20), any_obj(NULL), any_fn(self, (void *)PlayState_daybreak), any_classref(PlayState_MusicDay3))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAYBLEAK)), any_num(55), any_obj(NULL), any_obj(NULL), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_EVENINGFOGGY)), any_num(40), any_obj(NULL), any_obj(NULL), any_classref(PlayState_MusicNight4))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_NIGHTFOGGY)), any_num(60), any_num(30), any_fn(self, (void *)PlayState_phaseNightFive), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAWNBLEAK)), any_num(25), any_obj(NULL), any_fn(self, (void *)PlayState_daybreak), any_classref(PlayState_MusicDay4))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAYMONOCHROME)), any_num(60), any_obj(NULL), any_obj(NULL), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DUSKPINK)), any_num(15), any_obj(NULL), any_obj(NULL), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_NIGHTCLEAR)), any_num(70), any_num(30), any_fn(self, (void *)PlayState_phaseNightSix), any_classref(PlayState_MusicNight4))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAWNCLEARORANGE)), any_num(20), any_obj(NULL), any_fn(self, (void *)PlayState_daybreak), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAYCLEARCOLD)), any_num(40), any_obj(NULL), any_obj(NULL), any_classref(PlayState_MusicDay3))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DUSKCLEAR)), any_num(20), any_obj(NULL), any_obj(NULL), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_NIGHTSHINE)), any_num(70), any_num(30), any_fn(self, (void *)PlayState_phaseNightSeven), any_classref(PlayState_MusicNight3))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAWNREDMOON)), any_num(40), any_obj(NULL), any_fn(self, (void *)PlayState_daybreak), any_classref(PlayState_MusicDay5))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAYORANGESKY)), any_num(40), any_obj(NULL), any_obj(NULL), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DUSKFOGGY)), any_num(20), any_obj(NULL), any_obj(NULL), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_NIGHTPURPLE)), any_num(80), any_num(30), any_fn(self, (void *)PlayState_phaseNightEight), any_classref(PlayState_MusicNight4))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAWNBRIGHT)), any_num(20), any_obj(NULL), any_fn(self, (void *)PlayState_daybreak), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAYPASTEL)), any_num(75), any_obj(NULL), any_obj(NULL), any_classref(PlayState_MusicDay2))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DUSKTAN)), any_num(20), any_obj(NULL), any_obj(NULL), any_classref(PlayState_MusicNight4))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_NIGHTREDMOON)), any_num(60), any_num(30), any_fn(self, (void *)PlayState_phaseNightNine), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAWNBROWN)), any_num(20), any_obj(NULL), any_fn(self, (void *)PlayState_daybreak), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAYDUSTY)), any_num(40), any_obj(NULL), any_obj(NULL), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DUSKRED)), any_num(20), any_obj(NULL), any_obj(NULL), any_classref(PlayState_MusicNight3))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_NIGHTLONG)), any_num(60), any_num(30), any_fn(self, (void *)PlayState_phaseNightTen), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAWNEARLY)), any_num(15), any_obj(NULL), any_fn(self, (void *)PlayState_trollRetreat), any_obj(NULL)))));
	AS3_STORE_FIELD(As3List *, self, self->PHASES_CYCLE, LIST(any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAWNREDMOON)), any_num(20), any_obj(NULL), any_fn(self, (void *)PlayState_daybreak), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DAYPASTEL)), any_num(40), any_obj(NULL), any_obj(NULL), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_DUSKTAN)), any_num(20), any_obj(NULL), any_obj(NULL), any_obj(NULL))), any_obj(LIST((*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_NIGHTLONG)), any_num(30), any_obj(NULL), any_obj(NULL), any_classref(PlayState_MusicNight5))), any_obj(LIST(any_obj(NULL), any_num(55), any_obj(NULL), any_fn(self, (void *)PlayState_phaseNightCycle), any_obj(NULL)))));
	SUPER(FlxState_ctor((FlxState *)self));
	AS3_STORE_FIELD(const char *, self, self->restoreProgress, progress);
}

/* === INITIALIZATION ==// */
void PlayState_create(PlayState *self)
{
	FlxCamera *_t1;
	FlxPoint *_t2;
	AS3_SELF(self);
	AS3_NN(FlxCamera *, FlxG_camera)->bgColor = 0xFFafb4c2u;
	_t1 = FlxG_camera, AS3_STORE_FIELD(FlxRect *, AS3_NN(FlxCamera *, _t1), AS3_NN(FlxCamera *, _t1)->bounds, FlxRect_new(0, 0, PlayState_GAME_WIDTH, 196));
	AS3_NN(FlxRect *, FlxG_worldBounds)->width = PlayState_GAME_WIDTH;
	AS3_NN(FlxRect *, FlxG_worldBounds)->height = 300;
	/*FlxG.framerate = 30;*/
	PlayState_buildLevel((PlayState *)self, PlayState_LevelCity);
	Weather_tweenTo((Weather *)self->weather, (*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_FOGGY)), 0);
	if (PlayState_CHEATS) {
		FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(Minimap *, self, self->minimap, Minimap_new(0, (Number)(((int64_t)FlxG_height - 1)), (int32_t)(FlxG_width), 1))));
		Minimap_add((Minimap *)self->minimap, (FlxBasic *)self->trolls, 0xFF87B587u);
		Minimap_add((Minimap *)self->minimap, (FlxBasic *)self->trollsNoCollide, 0xFF0000FFu);
		Minimap_add((Minimap *)self->minimap, (FlxBasic *)self->player, 0xff765DB3u);
		Minimap_add((Minimap *)self->minimap, (FlxBasic *)self->beggars, 0xFF7D6841u);
		Minimap_add((Minimap *)self->minimap, (FlxBasic *)self->characters, 0xFFA281F8u);
		Minimap_add((Minimap *)self->minimap, (FlxBasic *)self->walls, 0xFF969696u);
	}
	PlayState_showCoins((PlayState *)self);
	/* Load up environment sounds */
	AS3_STORE_FIELD(FlxSound *, self, self->cicada, FlxG_play(PlayState_CicadaSound, 0.0, true, true));
	AS3_STORE_FIELD(FlxSound *, self, self->owls, FlxG_play(PlayState_OwlsSound, 0.0, true, true));
	AS3_STORE_FIELD(FlxSound *, self, self->birds, FlxG_play(PlayState_BirdsSound, 0.0, true, true));
	/* Camera */
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(CameraTarget *, self, self->cameraTarget, CameraTarget_new())));
	CameraTarget_set_target(self->cameraTarget, self->player);
	AS3_NN(FlxPoint *, AS3_NN(CameraTarget *, self->cameraTarget)->offset)->y = (-4);
	CameraTarget_snap((CameraTarget *)self->cameraTarget);
	FlxCamera_follow((FlxCamera *)FlxG_camera, (FlxObject *)self->cameraTarget, FlxCamera_STYLE_LOCKON);
	/* Set up some debugging */
	FlxG_watch(any_obj(self), "timeToNextPhase", NULL);
	FlxG_watch(any_obj(self->weather), "timeOfDay", NULL);
	FlxG_watch(any_obj(self->weather), "progress", NULL);
	FlxG_watch(any_obj(self->weather), "ambient", NULL);
	FlxG_watch(any_obj(self->weather), "ambientAmount", NULL);
	FlxG_watch(any_obj(self), "phase", NULL);
	/* Set up weathercontrols */
	if (PlayState_WEATHERCONTROLS) {
		AS3_STORE_FIELD(FlxInputText *, self, self->weatherInput, FlxInputText_new(10, 10, 400, 32, "", 0, NULL, 16, NULL));
		_t2 = AS3_NN(FlxInputText *, self->weatherInput)->scrollFactor, AS3_NN(FlxPoint *, _t2)->x = (AS3_NN(FlxPoint *, AS3_NN(FlxInputText *, self->weatherInput)->scrollFactor)->y = 0);
		FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->weatherInput);
		/* var setWeatherButton:FlxButton = new FlxButton(10,30,"SET", setWeatherFromInput); */
		/* setWeatherButton.scrollFactor.x = setWeatherButton.scrollFactor.y = 0; */
		/* add(setWeatherButton); */
		Mouse_show((Mouse *)FlxG_mouse, NULL, 1, 0, 0);
	}
}

void PlayState_setWeatherFromInput(PlayState *self)
{
	const char *txt = NULL;
	Any object = ANY_NULL;
	Any w = ANY_NULL;
	const char *k = NULL;
	uint32_t col = 0;
	Number f = NAN;
	uint32_t _i1;
	As3List *_l1;
	AS3_SELF(self);
	txt = TextField_get_text(FlxInputText_get_textField(self->weatherInput));
	TextField_set_text(FlxInputText_get_textField(self->weatherInput), "");
	object = JSON_parse(txt, any_obj(NULL));
	AS3_STORE_WB(InteractiveObject *, AS3_NN(Stage *, FlxG_get_stage())->focus, (InteractiveObject *)FlxInputText_get_textField(self->weatherInput));
	w = any_obj(Dict_of(12, "sky", any_num(0), "horizon", any_num(0), "haze", any_num(0), "darknessColor", any_num(0), "darkness", any_num(0), "contrast", any_num((-0.0)), "saturation", any_num(0), "ambient", any_num(0), "wind", any_num(0), "fog", any_num(0), "timeOfDay", any_num(0), "sunTint", any_num(0)));
	for (_l1 = any_keys(w), _i1 = 0; _l1 != NULL && _i1 < _l1->length; _i1++) {
		k = any_coerce_str(List_get(_l1, _i1));
		dyn_index_set_in(&PlayState_class, w, any_str(k), dyn_index_in(&PlayState_class, AS3_NN(Weather *, self->weather)->targetState, any_str(k)));
		if (dyn_has_in(AS3_SCOPE_PUBLIC, object, any_str(k))) {
			if (as3_streq(any_to_str(dyn_callv_site(&_dx1, &PlayState_class, dyn_index_in(&PlayState_class, object, any_str(k)), "substr", 2, (Any[]){any_num(0), any_num(2)})), "0x")) {
				col = AS3_UINT(parseInt(any_coerce_str(dyn_index_in(&PlayState_class, object, any_str(k)))));
				FlxG_log(any_str(AS3_CAT(k, ": ", as3_num_toString(col, 16))));
				dyn_index_set_in(&PlayState_class, w, any_str(k), any_num(col));
			} else {
				f = as3_parseFloat(any_to_str(dyn_index_in(&PlayState_class, object, any_str(k))));
				dyn_index_set_in(&PlayState_class, w, any_str(k), any_num(f));
				FlxG_log(any_str(AS3_CAT(k, ": ", as3_num_str(f))));
			}
		}
	}
	Weather_tweenTo((Weather *)self->weather, w, 10);
}

void PlayState_progressAll(PlayState *self)
{
	AS3_SELF(self);
	self->reachedVillage = true;
	self->recruitedCitizen = true;
	self->boughtItem = true;
	self->buyBowAdvice = true;
	self->buyScytheAdvice = true;
	self->expandedKingdomAdvice = true;
}

void PlayState_buildLevel(PlayState *self, const void *levelXML)
{
	As3Xml *oel = NULL;
	const void *backdropFarGraphic = NULL;
	const void *backdropCloseGraphic = NULL;
	int32_t waterHeight = 0;
	As3Xml *o = NULL;
	int32_t i = 0;
	uint32_t tileWidth = 0;
	uint32_t tileHeight = 0;
	const char *mapData = NULL;
	int32_t t = 0;
	FlxSprite *collider = NULL;
	Wall *w = NULL;
	Any _t1;
	Any _t2;
	FlxPoint *_t3;
	FlxPoint *_t4;
	AS3_SELF(self);
	/* Load XML */
	oel = Xml_new(as3_newv(levelXML, 0, NULL));
	/* Variables */
	backdropFarGraphic = ((_t1 = dyn_index_in(&PlayState_class, any_obj(self), any_str(Xml_attr(oel, "backdropFarImg")))), _t1.tag == ANY_T_CLASS ? any_to_classref(_t1) : NULL);
	backdropCloseGraphic = ((_t2 = dyn_index_in(&PlayState_class, any_obj(self), any_str(Xml_attr(oel, "backdropCloseImg")))), _t2.tag == ANY_T_CLASS ? any_to_classref(_t2) : NULL);
	waterHeight = AS3_INT(as3_str_num(Xml_attr(oel, "waterHeight")));
	AS3_STORE_FIELD(FlxSprite *, self, self->darkness, FlxSprite_makeGraphic((FlxSprite *)(FlxSprite_new(0, 0, NULL)), FlxG_width, FlxG_height, 0x88000000u, false, NULL));
	/* Basic setup */
	AS3_STORE_FIELD(Weather *, self, self->weather, Weather_new());
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(Sky *, self, self->sky, Sky_new(self->weather))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(SunMoon *, self, self->sunmoon, SunMoon_new(self->weather))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxBackdrop *, self, self->backdropFar, FlxBackdrop_new(backdropFarGraphic, 0.15, 0.2, 0xFF717565u))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxBackdrop *, self, self->backdropClose, FlxBackdrop_new(backdropCloseGraphic, 0.3, 0.2, 0xFF555849u))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxGroup *, self, self->backdrop, FlxGroup_new(0))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(Haze *, self, self->haze, Haze_new(0, 0, self->weather))));
	/* Movables */
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxGroup *, self, self->archers, FlxGroup_new(10))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxGroup *, self, self->objects, FlxGroup_new(0))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxGroup *, self, self->shops, FlxGroup_new(0))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxGroup *, self, self->bunnies, FlxGroup_new(0))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxGroup *, self, self->beggars, FlxGroup_new(0))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxSprite *, self, self->player, (FlxSprite *)Player_new(100, 68))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxGroup *, self, self->characters, FlxGroup_new(0))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxGroup *, self, self->trolls, FlxGroup_new(0))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxGroup *, self, self->trollsNoCollide, FlxGroup_new(0))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxGroup *, self, self->walls, FlxGroup_new(0))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxGroup *, self, self->coins, FlxGroup_new(100))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxGroup *, self, self->gibs, FlxGroup_new(200))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxGroup *, self, self->indicators, FlxGroup_new(0))));
	/* Level */
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxGroup *, self, self->level, FlxGroup_new(0))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxTilemap *, self, self->floor_, FlxTilemap_new())));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxGroup *, self, self->farmlands, FlxGroup_new(0))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxGroup *, self, self->props, FlxGroup_new(0))));
	/* Effects */
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxGroup *, self, self->lights, FlxGroup_new(0))));
	_t3 = AS3_NN(FlxSprite *, self->darkness)->scrollFactor, AS3_NN(FlxPoint *, _t3)->x = (AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->darkness)->scrollFactor)->y = 0);
	AS3_STORE_WB(const char *, AS3_NN(FlxSprite *, self->darkness)->blend, "multiply");
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->darkness);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxText *, self, self->text, FlxText_new(10, 138, FlxG_width, "TEXT", true))));
	/* FlxG.log(font) */
	FlxText_setFormat((FlxText *)self->text, "04b03", 8, 0xFFFFFFFFu, "left", 0xCC333333u);
	AS3_NN(FlxText *, self->text)->visible = false;
	AS3_NN(FlxPoint *, AS3_NN(FlxText *, self->text)->scrollFactor)->x = 0;
	FlxSprite_set_alpha((FlxSprite *)self->text, 1.0);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxText *, self, self->centerText, FlxText_new(0, (((Number)FlxG_height / 2) - 32), FlxG_width, "TEXT", true))));
	FlxText_setFormat((FlxText *)self->centerText, "04b03", 32, 0xFFFFFFFFu, "center", 0xAA333333u);
	AS3_NN(FlxText *, self->centerText)->visible = false;
	AS3_NN(FlxPoint *, AS3_NN(FlxText *, self->centerText)->scrollFactor)->x = 0;
	FlxSprite_set_alpha((FlxSprite *)self->centerText, 1.0);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(Water *, self, self->water, Water_new((-4), waterHeight, (int32_t)(uint32_t)(((int64_t)FlxG_width + 8)), 44, self->lights, self->weather, 0xFF686C53u, 0.3))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxGroup *, self, self->arrows, FlxGroup_new(64))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxGroup *, self, self->fx, FlxGroup_new(0))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(Coinsack *, self, self->sack, Coinsack_new(270, 2))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(Fog *, self, self->fog, Fog_new(self->weather))));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)(AS3_STORE_FIELD(FlxSprite *, self, self->noise, FlxSprite_new(0, 0, NULL))));
	_t4 = AS3_NN(FlxSprite *, self->noise)->scrollFactor, AS3_NN(FlxPoint *, _t4)->x = (AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->noise)->scrollFactor)->y = 0);
	FlxSprite_makeGraphic((FlxSprite *)self->noise, FlxG_width, FlxG_height, 0xFFFF00FFu, false, NULL);
	BitmapData_noise((BitmapData *)(FlxSprite_get_pixels(self->noise)), 0, 0, 255, 7, true);
	FlxSprite_set_alpha(self->noise, 0.015);
	/* Add backdrop objects */
	if (!any_eq(any_obj(Xml_child(oel, "backdrop")), ANY_UNDEF)) {
		PlayState_buildObjects((PlayState *)self, Xml_child(Xml_childAt(oel, "backdrop", 0), "*"), self->backdrop);
		for (i = 0; i < AS3_NN(FlxGroup *, self->backdrop)->length; i++) {
			dyn_set_site(&_dx3, &PlayState_class, dyn_get_site(&_dx2, &PlayState_class, List_get(AS3_NN(FlxGroup *, self->backdrop)->members, i), "scrollFactor"), "x", any_num(0.5));
		}
	}
	/* Add Ground Tiles */
	if (!any_eq(any_obj(Xml_child(oel, "ground")), ANY_UNDEF)) {
		tileWidth = AS3_UINT(as3_str_num(Xml_attr(Xml_childAt(oel, "ground", 0), "tileWidth")));
		tileHeight = AS3_UINT(as3_str_num(Xml_attr(Xml_childAt(oel, "ground", 0), "tileHeight")));
		mapData = XmlList_toString(AS3_NN(As3List *, Xml_child(oel, "ground")));
		FlxTilemap_loadMap((FlxTilemap *)self->floor_, mapData, PlayState_TilesImg, tileWidth, tileHeight, FlxTilemap_OFF, 0, 1, 1);
	}
	AS3_STORE_FIELD(As3List *, self, self->grassTiles, List_new());
	for (i = 0; (int64_t)i < (int64_t)(AS3_NN(FlxTilemap *, self->floor_)->widthInTiles); i++) {
		t = (int32_t)(FlxTilemap_getTile((FlxTilemap *)self->floor_, AS3_UINT(i), 4));
		if ((((t >= 7) && (t <= 11))) || (((t >= 17) && (t <= 18)))) {
			List_push(AS3_NN(As3List *, self->grassTiles), any_num(i));
		}
	}
	/* Add ground collision proxy because this is a flat level. */
	collider = FlxSprite_makeGraphic((FlxSprite *)(FlxSprite_new(0, 132.2, NULL)), AS3_UINT(AS3_NN(FlxRect *, FlxG_worldBounds)->width), 32, AS3_UINT(0x00FF00FF), false, NULL);
	AS3_NN(FlxSprite *, collider)->immovable = true;
	FlxGroup_add((FlxGroup *)self->level, (FlxBasic *)collider);
	collider = FlxSprite_makeGraphic((FlxSprite *)(FlxSprite_new(0, 0, NULL)), 8, 200, AS3_UINT(0x00FF00FF), false, NULL);
	AS3_NN(FlxSprite *, collider)->immovable = true;
	FlxGroup_add((FlxGroup *)self->level, (FlxBasic *)collider);
	collider = FlxSprite_makeGraphic((FlxSprite *)(FlxSprite_new((AS3_NN(FlxRect *, FlxG_worldBounds)->width - 8), 0, NULL)), 8, 200, AS3_UINT(0x00FF00FF), false, NULL);
	AS3_NN(FlxSprite *, collider)->immovable = true;
	FlxGroup_add((FlxGroup *)self->level, (FlxBasic *)collider);
	/* Add Walls */
	if (!any_eq(any_obj(Xml_child(oel, "walls")), ANY_UNDEF)) {
		PlayState_buildObjects((PlayState *)self, Xml_child(Xml_childAt(oel, "walls", 0), "*"), self->walls);
	}
	/* Set the closest walls to a first build stage */
	for (i = 0; i < AS3_NN(FlxGroup *, self->walls)->length; i++) {
		w = AS3_AS(any_to_inst(List_get(AS3_NN(FlxGroup *, self->walls)->members, i)), Wall);
		if ((((AS3_NN(Wall *, w)->x + AS3_NN(Wall *, w)->width)) > self->kingdomLeft) && (AS3_NN(Wall *, w)->x < self->kingdomRight)) {
			Wall_build((Wall *)w);
		}
	}
	/* Add level objects */
	if (!any_eq(any_obj(Xml_child(oel, "objects")), ANY_UNDEF)) {
		PlayState_buildObjects((PlayState *)self, Xml_child(Xml_childAt(oel, "objects", 0), "Shop"), self->shops);
		PlayState_buildObjects((PlayState *)self, Xml_child(Xml_childAt(oel, "objects", 0), "Castle"), self->objects);
	}
	/* Add level objects */
	if (!any_eq(any_obj(Xml_child(oel, "farmlands")), ANY_UNDEF)) {
		PlayState_buildObjects((PlayState *)self, Xml_child(Xml_childAt(oel, "farmlands", 0), "*"), self->farmlands);
	}
	/* Add props */
	if (!any_eq(any_obj(Xml_child(oel, "props")), ANY_UNDEF)) {
		PlayState_buildObjects((PlayState *)self, Xml_child(Xml_childAt(oel, "props", 0), "*"), self->props);
	}
	/* Add lights */
	if (!any_eq(any_obj(Xml_child(oel, "lights")), ANY_UNDEF)) {
		PlayState_buildObjects((PlayState *)self, Xml_child(Xml_childAt(oel, "lights", 0), "*"), self->lights);
	}
}

/**
 * Builds and adds to groups the objects from given xml nodes
 */
void PlayState_buildObjects(PlayState *self, As3List *volatile nodes, FlxGroup *volatile group)
{
	As3Xml *volatile node = NULL;
	const char *volatile objType = NULL;
	FlxSprite *volatile obj = NULL;
	const void *volatile classRef = NULL;
	const void *volatile simpleGraphic = NULL;
	uint32_t _i1;
	As3List *_l1;
	Any _t3;
	AS3_SELF(self);
	for (_l1 = nodes, _i1 = 0; _l1 != NULL && _i1 < _l1->length; _i1++) {
		if (!list_has_item(_l1, _i1))
			continue;
		node = any_to_xml(List_get(_l1, _i1));
		objType = Xml_name(node);
		{
			As3Try _try2;
			bool _try2_pass = false;
			as3_try_enter(&_try2);
			if (setjmp(_try2.jb) == 0) {
				classRef = ((_t3 = any_classref(as3_getDefinitionByName(objType))), _t3.tag == ANY_T_CLASS ? any_to_classref(_t3) : NULL);
				obj = AS3_ANY_TO(FlxSprite *, as3_newv(classRef, 2, (Any[]){any_str(Xml_attr(node, "x")), any_str(Xml_attr(node, "y"))}), &FlxSprite_class);
				as3_try_leave();
			}
			else if (as3_is(any_to_inst(_try2.error), &ReferenceError_class)) {
				ReferenceError *error = AS3_ANY_TO(ReferenceError *, _try2.error, &ReferenceError_class);
				(void)error;
				simpleGraphic = any_to_classref(dyn_index_in(&PlayState_class, any_obj(self), any_str(AS3_CAT(objType, "Img"))));
				/* getDefinitionByName(objType+"Img") as Class; */
				obj = FlxSprite_new(as3_str_num(Xml_attr(node, "x")), as3_str_num(Xml_attr(node, "y")), simpleGraphic);
			}
			else
				_try2_pass = true; /* no catch for this error: on to the next try, after finally */
			if (_try2_pass)
				as3_throw(_try2.error);
		}
		FlxGroup_add((FlxGroup *)group, (FlxBasic *)obj);
	}
}

/* === GAME LOGIC ===// */
void PlayState_update(PlayState *self)
{
	Number p = NAN;
	Number probAdd = NAN;
	int32_t rx = 0;
	Citizen *c = NULL;
	Citizen *h = NULL;
	int32_t _t1;
	FlxText *_t2;
	Number _t3;
	AS3_SELF(self);
	/* Collisions */
	if (as3_str_truthy(self->restoreProgress)) {
		PlayState_setProgress((PlayState *)self, self->restoreProgress);
		AS3_STORE_FIELD(const char *, self, self->restoreProgress, NULL);
	}
	FlxG_collide((FlxBasic *)self->level, (FlxBasic *)self->coins, any_obj(NULL));
	FlxG_collide((FlxBasic *)self->level, (FlxBasic *)self->trolls, any_obj(NULL));
	FlxG_collide((FlxBasic *)self->level, (FlxBasic *)self->trollsNoCollide, any_obj(NULL));
	FlxG_collide((FlxBasic *)self->level, (FlxBasic *)self->gibs, any_obj(NULL));
	FlxG_collide((FlxBasic *)self->trolls, (FlxBasic *)self->trolls, any_obj(NULL));
	FlxG_overlap((FlxBasic *)self->trolls, (FlxBasic *)self->walls, any_fn(self, (void *)PlayState_trollWall), any_obj(NULL));
	FlxG_overlap((FlxBasic *)self->trollsNoCollide, (FlxBasic *)self->walls, any_fn(self, (void *)PlayState_trollWall), any_obj(NULL));
	FlxG_overlap((FlxBasic *)self->arrows, (FlxBasic *)self->trolls, any_fn(self, (void *)PlayState_trollShot), any_obj(NULL));
	FlxG_overlap((FlxBasic *)self->arrows, (FlxBasic *)self->trollsNoCollide, any_fn(self, (void *)PlayState_trollShot), any_obj(NULL));
	FlxG_overlap((FlxBasic *)self->arrows, (FlxBasic *)self->bunnies, any_fn(self, (void *)PlayState_bunnyShot), any_obj(NULL));
	FlxG_overlap((FlxBasic *)self->coins, (FlxBasic *)self->characters, any_fn(self, (void *)PlayState_pickUpCoin), any_obj(NULL));
	FlxG_overlap((FlxBasic *)self->coins, (FlxBasic *)self->player, any_fn(self, (void *)PlayState_pickUpCoin), any_obj(NULL));
	FlxG_overlap((FlxBasic *)self->coins, (FlxBasic *)self->beggars, any_fn(self, (void *)PlayState_pickUpCoin), any_obj(NULL));
	FlxG_overlap((FlxBasic *)self->coins, (FlxBasic *)self->trolls, any_fn(self, (void *)PlayState_pickUpCoin), any_obj(NULL));
	FlxG_overlap((FlxBasic *)self->coins, (FlxBasic *)self->trollsNoCollide, any_fn(self, (void *)PlayState_pickUpCoin), any_obj(NULL));
	FlxG_overlap((FlxBasic *)self->trolls, (FlxBasic *)self->characters, any_fn(self, (void *)PlayState_trollHit), any_obj(NULL));
	FlxG_overlap((FlxBasic *)self->trollsNoCollide, (FlxBasic *)self->characters, any_fn(self, (void *)PlayState_trollHit), any_obj(NULL));
	FlxG_overlap((FlxBasic *)self->trolls, (FlxBasic *)self->beggars, any_fn(self, (void *)PlayState_trollHit), any_obj(NULL));
	FlxG_overlap((FlxBasic *)self->trollsNoCollide, (FlxBasic *)self->beggars, any_fn(self, (void *)PlayState_trollHit), any_obj(NULL));
	if (!((PlayState_CHEATS && self->untouchable))) {
		FlxG_overlap((FlxBasic *)self->trolls, (FlxBasic *)self->player, any_fn(self, (void *)PlayState_trollHit), any_obj(NULL));
		FlxG_overlap((FlxBasic *)self->trollsNoCollide, (FlxBasic *)self->player, any_fn(self, (void *)PlayState_trollHit), any_obj(NULL));
	}
	FlxG_overlap((FlxBasic *)self->characters, (FlxBasic *)self->player, any_fn(self, (void *)PlayState_giveTaxes), any_obj(NULL));
	/* Update weather */
	Weather_update((Weather *)self->weather);
	/* Gamestate */
	if (self->timeToNextPhase <= 0) {
		PlayState_nextPhase((PlayState *)self);
	} else if (!self->phasesPaused) {
		self->timeToNextPhase -= FlxG_elapsed;
	}
	self->kingdomRight = Math_max((((Number)PlayState_GAME_WIDTH / 2) + ((Number)PlayState_MIN_KINGDOM_WIDTH / 2)), (self->kingdomRight - (FlxG_elapsed * 4)));
	self->kingdomLeft = Math_min((((Number)PlayState_GAME_WIDTH / 2) - ((Number)PlayState_MIN_KINGDOM_WIDTH / 2)), (self->kingdomLeft + (FlxG_elapsed * 4)));
	/* Spawn bunnies using logistic growth */
	p = ((Number)(((int64_t)(FlxGroup_countLiving((FlxGroup *)self->bunnies)) + 2)) / (((int64_t)PlayState_MAX_BUNNIES + 2)));
	if (self->bunnySpawnTimer <= 0) {
		self->bunnySpawnTimer = PlayState_MIN_BUNNY_SPAWNTIME;
		probAdd = (0.5 + ((2 * p) * ((1 - p))));
		if (FlxG_random() < probAdd) {
			rx = AS3_INT((FlxG_random() * List_length(AS3_NN(As3List *, self->grassTiles))));
			FlxGroup_add((FlxGroup *)self->bunnies, (FlxBasic *)Bunny_new(AS3_INT((any_to_num(List_get(self->grassTiles, rx)) * 32)), 0));
		}
	} else {
		self->bunnySpawnTimer -= FlxG_elapsed;
	}
	/* Spawn beggars */
	if (FlxGroup_countLiving((FlxGroup *)self->beggars) < self->minBeggars) {
		FlxGroup_add((FlxGroup *)self->beggars, (FlxBasic *)(_t1 = AS3_INT((((FlxG_random() < 0.5)) ? 16 : (Number)(((int64_t)PlayState_GAME_WIDTH - 16)))), Citizen_new(_t1, 0)));
	}
	/* Spawn trolls */
	PlayState_updateTrollSpawn((PlayState *)self);
	self->trollSpawnTimer -= FlxG_elapsed;
	if (self->retreatDelay > 0) {
		self->retreatDelay -= FlxG_elapsed;
		if (self->retreatDelay <= 0) {
			FlxGroup_callAll((FlxGroup *)self->trolls, "retreat", true);
			FlxGroup_callAll((FlxGroup *)self->trollsNoCollide, "retreat", true);
		}
	}
	/* Text update */
	if (self->textTimeout <= 0) {
		PlayState_showText((PlayState *)self, NULL);
	} else {
		_t2 = self->text, FlxSprite_set_alpha((FlxSprite *)_t2, (_t3 = Math_min(PlayState_TEXT_MAX_ALPHA, self->textTimeout)));
		self->textTimeout -= FlxG_elapsed;
	}
	if (AS3_NN(FlxText *, self->centerText)->visible && (FlxSprite_get_alpha((FlxSprite *)self->centerText) < 0.001)) {
		AS3_NN(FlxText *, self->centerText)->visible = false;
	} else {
		FlxSprite_set_alpha((FlxSprite *)self->centerText, (FlxSprite_get_alpha((FlxSprite *)self->centerText) - (0.05 * FlxG_elapsed)));
	}
	/* Camera follow timeout */
	if (CameraTarget_get_target(self->cameraTarget) != self->player) {
		if (self->cameraTimeout <= 0) {
			/* Reset the cameratarget. */
			CameraTarget_set_target(self->cameraTarget, self->player);
			AS3_NN(CameraTarget *, self->cameraTarget)->lead = 48;
		} else {
			self->cameraTimeout -= FlxG_elapsed;
		}
	}
	/* Progress update */
	if ((AS3_NN(FlxSprite *, self->player)->x > ((Number)PlayState_GAME_WIDTH / 2)) && !self->reachedVillage) {
		self->reachedVillage = true;
		if (AS3_NN(FlxGroup *, self->beggars)->length > 0) {
			PlayState_panTo((PlayState *)self, AS3_ITEM_TO(FlxSprite *, List_get(AS3_NN(FlxGroup *, self->beggars)->members, 0), List_getObj(AS3_NN(FlxGroup *, self->beggars)->members, 0), &FlxSprite_class), 5.0, 0);
			PlayState_showText((PlayState *)self, "Throw some coins [DOWN] near them.");
		}
	}
	if ((self->recruitedCitizen && !self->boughtItem) && !self->buyBowAdvice) {
		self->buyBowAdvice = true;
		PlayState_showText((PlayState *)self, "Buy them bows to defend and hunt for you.");
		PlayState_panTo((PlayState *)self, AS3_ITEM_TO(FlxSprite *, List_get(AS3_NN(FlxGroup *, self->shops)->members, 1), List_getObj(AS3_NN(FlxGroup *, self->shops)->members, 1), &FlxSprite_class), 7.5, 0);
	}
	if ((self->buyBowAdvice && !self->buyScytheAdvice) && (CameraTarget_get_target(self->cameraTarget) == self->player)) {
		self->buyScytheAdvice = true;
		PlayState_showText((PlayState *)self, "Buy them scythes to build and farm for you.");
		PlayState_panTo((PlayState *)self, AS3_ITEM_TO(FlxSprite *, List_get(AS3_NN(FlxGroup *, self->shops)->members, 0), List_getObj(AS3_NN(FlxGroup *, self->shops)->members, 0), &FlxSprite_class), 7.5, 0);
	}
	if ((((self->boughtItem && !self->expandedKingdomAdvice) && (AS3_NN(FlxGroup *, self->characters)->length >= 4)) && (AS3_NN(Weather *, self->weather)->timeOfDay > 0.3)) && (AS3_NN(Weather *, self->weather)->timeOfDay < 0.6)) {
		self->expandedKingdomAdvice = true;
		PlayState_showText((PlayState *)self, "Expand your kingdom by building a wall here.");
		PlayState_panTo((PlayState *)self, AS3_ITEM_TO(FlxSprite *, List_get(AS3_NN(FlxGroup *, self->walls)->members, 1), List_getObj(AS3_NN(FlxGroup *, self->walls)->members, 1), &FlxSprite_class), 5.0, (-12));
	}
	PlayState_updateEnvironmentSounds((PlayState *)self);
	if (self->gameover && Mouse_justPressed((Mouse *)FlxG_mouse)) {
		Mouse_hide((Mouse *)FlxG_mouse);
		/* var newState:PlayState = new PlayState(savedProgress); */
		/* FlxG.switchState(newState); */
		FlxG_switchState((FlxState *)PlayState_new(self->savedProgress));
		/* FlxG.log("Switching gamestate") */
	}
	SUPER(FlxGroup_update((FlxGroup *)self));
	if (Input_justPressed((Input *)FlxG_keys, "S")) {
		if (as3_streq(AS3_NN(Stage *, FlxG_get_stage())->displayState, "normal")) {
			AS3_STORE_WB(const char *, AS3_NN(Stage *, FlxG_get_stage())->displayState, "fullScreen");
		} else {
			AS3_STORE_WB(const char *, AS3_NN(Stage *, FlxG_get_stage())->displayState, "normal");
		}
	}
	if (PlayState_CHEATS) {
		if (Input_justPressed((Input *)FlxG_keys, "F")) {
			c = Citizen_new(AS3_INT(((Number)((self->kingdomRight + self->kingdomLeft)) / 2)), 0);
			FlxGroup_add((FlxGroup *)self->characters, (FlxBasic *)c);
			Citizen_morph((Citizen *)c, Citizen_FARMER);
			PlayState_showText((PlayState *)self, "Spawned farmer.");
		}
		if (Input_justPressed((Input *)FlxG_keys, "H")) {
			h = Citizen_new(AS3_INT(((Number)((self->kingdomRight + self->kingdomLeft)) / 2)), 0);
			FlxGroup_add((FlxGroup *)self->characters, (FlxBasic *)h);
			Citizen_morph((Citizen *)h, Citizen_HUNTER);
			PlayState_showText((PlayState *)self, "Spawned farmer.");
		}
		if (Input_justPressed((Input *)FlxG_keys, "T")) {
			self->cheatNoTrolls = !self->cheatNoTrolls;
			PlayState_showText((PlayState *)self, AS3_CAT("Trolls ", ((self->cheatNoTrolls ? "disabled" : "enabled"))));
		}
		if (Input_justPressed((Input *)FlxG_keys, "U")) {
			self->untouchable = !self->untouchable;
			PlayState_showText((PlayState *)self, AS3_CAT("Untouchable ", ((self->untouchable ? "enabled" : "disabled"))));
		}
		if (Input_justPressed((Input *)FlxG_keys, "N")) {
			self->timeToNextPhase = 1.0;
			PlayState_showText((PlayState *)self, "Skip phase.");
		}
		if (Input_justPressed((Input *)FlxG_keys, "B")) {
			FlxGroup_add((FlxGroup *)self->beggars, (FlxBasic *)Citizen_new(AS3_INT(((Number)((self->kingdomRight + self->kingdomLeft)) / 2)), 0));
			PlayState_showText((PlayState *)self, "Spawned beggar.");
		}
		if (Input_justPressed((Input *)FlxG_keys, "I")) {
			self->trollBig = !self->trollBig;
			PlayState_showText((PlayState *)self, AS3_CAT("Trolls ", ((self->trollBig ? "big." : "normal."))));
		}
		if (Input_justPressed((Input *)FlxG_keys, "A")) {
			PlayState_progressAll((PlayState *)self);
			PlayState_showText((PlayState *)self, "Full progress");
		}
		if (Input_justPressed((Input *)FlxG_keys, "R")) {
			PlayState_spawnTrolls((PlayState *)self, 2);
			PlayState_showText((PlayState *)self, "Spawned 2 trolls");
		}
		if (Input_justPressed((Input *)FlxG_keys, "P")) {
			self->phasesPaused = !self->phasesPaused;
			PlayState_showText((PlayState *)self, AS3_CAT("Phases ", ((self->phasesPaused ? "paused" : "resumed"))));
		}
		if (Input_justPressed((Input *)FlxG_keys, "ENTER")) {
			PlayState_setWeatherFromInput((PlayState *)self);
		}
		if (Input_justPressed((Input *)FlxG_keys, "C")) {
			AS3_NN(Player *, (AS3_AS((void *)self->player, Player)))->coins += 1;
			PlayState_showText((PlayState *)self, AS3_CAT(as3_num_str(AS3_NN(Player *, (AS3_AS((void *)self->player, Player)))->coins), " coins."));
		}
		if (Input_justPressed((Input *)FlxG_keys, "ONE")) {
			/* setProgress('D1 A2 X1000 B2 P0 F0 H0 W000011 C0 G7 S00'); */
		}
		if (Input_justPressed((Input *)FlxG_keys, "TWO")) {
			/* setProgress('D2 A7 X1000 B2 P0 F1 H2 W000011 C0 G4 S00'); */
		}
		if (Input_justPressed((Input *)FlxG_keys, "THREE")) {
			PlayState_setProgress((PlayState *)self, "D3 A12 X1713 B2 P0 F2 H4 W010011 C1 S01 G3");
		}
		if (Input_justPressed((Input *)FlxG_keys, "FOUR")) {
			PlayState_setProgress((PlayState *)self, "D4 A17 X1932 B2 P1 F3 H6 W220021 C1 S02 G7");
		}
		if (Input_justPressed((Input *)FlxG_keys, "FIVE")) {
			PlayState_setProgress((PlayState *)self, "D5 A21 X1899 B4 P1 F3 H6 W010031 C2 S00 G0");
		}
		if (Input_justPressed((Input *)FlxG_keys, "SIX")) {
			PlayState_setProgress((PlayState *)self, "D6 A25 X2235 B2 P2 F1 H10 W010031 C2 S11 G0");
		}
		if (Input_justPressed((Input *)FlxG_keys, "SEVEN")) {
			PlayState_setProgress((PlayState *)self, "D7 A29 X2146 B2 P5 F2 H8 W030031 C2 S00 G0");
		}
		if (Input_justPressed((Input *)FlxG_keys, "EIGHT")) {
			PlayState_setProgress((PlayState *)self, "D8 A33 X2318 B3 P1 F6 H9 W040011 C2 S01 G2");
		}
		if (Input_justPressed((Input *)FlxG_keys, "NINE")) {
			PlayState_setProgress((PlayState *)self, "D9 A37 X1467 B2 P1 F6 H7 W140041 C2 S02 G0");
		}
	}
}

void PlayState_phaseFirst(PlayState *self)
{
	AS3_SELF(self);
	FlxGroup_add((FlxGroup *)self->beggars, (FlxBasic *)Citizen_new(AS3_INT((self->kingdomRight + 580)), 0));
	FlxGroup_add((FlxGroup *)self->beggars, (FlxBasic *)Citizen_new(AS3_INT((self->kingdomRight + 600)), 0));
	self->minBeggars = 2;
}

void PlayState_phaseBeforeNightOne(PlayState *self)
{
	AS3_SELF(self);
	PlayState_showText((PlayState *)self, "Night comes, be careful.");
}

void PlayState_phaseNightOne(PlayState *self)
{
	AS3_SELF(self);
	PlayState_trollStats((PlayState *)self, 24, 1, 20, 999999, false, 16.0);
	/* Nojump */
	PlayState_spawnTrolls((PlayState *)self, 2);
	if (AS3_NN(FlxSprite *, self->player)->x < ((Number)PlayState_GAME_WIDTH / 2)) {
		PlayState_panTo((PlayState *)self, AS3_ITEM_TO(FlxSprite *, List_get(AS3_NN(FlxGroup *, self->trolls)->members, 0), List_getObj(AS3_NN(FlxGroup *, self->trolls)->members, 0), &FlxSprite_class), 8.0, 0);
	} else {
		PlayState_panTo((PlayState *)self, AS3_ITEM_TO(FlxSprite *, List_get(AS3_NN(FlxGroup *, self->trolls)->members, 1), List_getObj(AS3_NN(FlxGroup *, self->trolls)->members, 1), &FlxSprite_class), 8.0, 0);
	}
	PlayState_showText((PlayState *)self, "They will noodle your stuff away.");
}

/* These trolls still won't scale your lowest walls */
void PlayState_phaseNightTwo(PlayState *self)
{
	AS3_SELF(self);
	PlayState_trollStats((PlayState *)self, 26, 1, 20, 2, false, 12.0);
	/* Jump0 */
	PlayState_spawnTrolls((PlayState *)self, 12);
}

/* These WILL scale the lowest walls */
void PlayState_phaseNightThree(PlayState *self)
{
	AS3_SELF(self);
	PlayState_trollStats((PlayState *)self, 26, 1, 30, 2, false, 12.0);
	/* Grunts */
	PlayState_spawnTrolls((PlayState *)self, 20);
}

/* The trolls are a little tougher now. */
void PlayState_phaseNightFour(PlayState *self)
{
	AS3_SELF(self);
	PlayState_trollStats((PlayState *)self, 26, 3, 30, 2, false, 12.0);
	PlayState_spawnTrolls((PlayState *)self, 24);
}

/* They are faster but more chaotic, they might */
/* break your walls, which will kill you in the next wave. */
void PlayState_phaseNightFive(PlayState *self)
{
	AS3_SELF(self);
	PlayState_trollStats((PlayState *)self, 35, 2, 38, 2, false, 4.0);
	/* Chaotic */
	PlayState_spawnTrolls((PlayState *)self, 36);
}

/* These trolls will scale the stone walls */
void PlayState_phaseNightSix(PlayState *self)
{
	AS3_SELF(self);
	PlayState_trollStats((PlayState *)self, 30, 3, 45, 2, false, 10.0);
	PlayState_spawnTrolls((PlayState *)self, 8);
}

/* Boss wave trolls */
void PlayState_phaseNightSeven(PlayState *self)
{
	AS3_SELF(self);
	/* trollMaxSpeed = 30; */
	/* trollHealth = 1 */
	/* spawnTrolls(32); */
	PlayState_trollStats((PlayState *)self, 20, 30, 10, 999999, true, 16.0);
	PlayState_spawnTrolls((PlayState *)self, 2);
}

/* Since the boss probably broke your walls */
/* these trolls jump very high, there is no */
/* disadvantage to not having walls. */
/* You will need them back in the next wave though. */
void PlayState_phaseNightEight(PlayState *self)
{
	AS3_SELF(self);
	PlayState_trollStats((PlayState *)self, 40, 4, 50, 3, false, 12.0);
	PlayState_spawnTrolls((PlayState *)self, 16);
}

/* You need the highest walls here */
void PlayState_phaseNightNine(PlayState *self)
{
	AS3_SELF(self);
	PlayState_trollStats((PlayState *)self, 30, 4, 45, 4, false, 8.0);
	PlayState_spawnTrolls((PlayState *)self, 24);
}

/* Kill the player off */
void PlayState_phaseNightTen(PlayState *self)
{
	AS3_SELF(self);
	PlayState_trollStats((PlayState *)self, 20, 30, 10, 999999, true, 16.0);
	/* Boss */
	PlayState_spawnTrolls((PlayState *)self, 4);
	PlayState_trollStats((PlayState *)self, 30, 4, 45, 4, false, 8.0);
	/* Strong */
	PlayState_spawnTrolls((PlayState *)self, 20);
	PlayState_trollStats((PlayState *)self, 40, 2, 50, 3, false, 12.0);
	/* Jumper */
	PlayState_spawnTrolls((PlayState *)self, 10);
	PlayState_trollStats((PlayState *)self, 26, 1, 30, 2, false, 12.0);
	/* Grunts */
	PlayState_spawnTrolls((PlayState *)self, 40);
}

void PlayState_phaseNightCycle(PlayState *self)
{
	Number difficulty = NAN;
	AS3_SELF(self);
	difficulty = (MochiDigits_get_value(self->day) - 10);
	PlayState_trollStats((PlayState *)self, 30, (3 + (2 * difficulty)), 45, 4, false, 8.0);
	/* Strong */
	PlayState_spawnTrolls((PlayState *)self, AS3_INT((10 + difficulty)));
	if (as3_mod(MochiDigits_get_value(self->day), 2) == 0) {
		PlayState_trollStats((PlayState *)self, 20, 30, 10, 999999, true, 16.0);
		/* Boss */
		PlayState_spawnTrolls((PlayState *)self, AS3_INT((2 * difficulty)));
	}
}

void PlayState_nextPhase(PlayState *self)
{
	As3List *currentPhase = NULL;
	int32_t p = 0;
	Number weatherTweenTime = NAN;
	PlayState *_t1;
	AS3_SELF(self);
	if (self->phasesPaused) {
		return;
	}
	if ((int64_t)self->phase < (int64_t)(List_length(AS3_NN(As3List *, self->PHASES)))) {
		currentPhase = ((As3List *)List_getObj(self->PHASES, self->phase));
	} else {
		p = AS3_INT(as3_mod((((int64_t)self->phase - (List_length(AS3_NN(As3List *, self->PHASES))))), 5));
		currentPhase = ((As3List *)List_getObj(self->PHASES_CYCLE, p));
	}
	self->timeToNextPhase = any_to_num(List_get(currentPhase, 1));
	/* Transform weather */
	if (any_is_null(List_get(currentPhase, 2))) {
		weatherTweenTime = (self->timeToNextPhase * 0.7);
	} else {
		weatherTweenTime = any_to_num(List_get(currentPhase, 2));
	}
	if (!any_is_null(List_get(currentPhase, 0))) {
		Weather_tweenTo((Weather *)self->weather, List_get(currentPhase, 0), weatherTweenTime);
	}
	self->phase += 1;
	/* Call the function to do custom actions if there is one */
	if (!any_is_null(List_get(currentPhase, 3))) {
		any_callv(List_get(currentPhase, 3), 0, NULL);
	}
	/* Play music */
	if (!any_is_null(List_get(currentPhase, 4))) {
		if (self->music != NULL) {
			FlxSound_stop((FlxSound *)self->music);
		}
		_t1 = self, AS3_STORE_FIELD(FlxSound *, AS3_NN(PlayState *, _t1), AS3_NN(PlayState *, _t1)->music, FlxG_play(any_to_classref(List_get(currentPhase, 4)), 1.0, false, true));
		FlxG_log(any_str(AS3_CAT("Playing ", any_to_str(List_get(currentPhase, 4)))));
	}
}

void PlayState_updateEnvironmentSounds(PlayState *self)
{
	Number v = NAN;
	AS3_SELF(self);
	v = (1 - Math_pow(((Number)(Math_abs((AS3_NN(Weather *, self->weather)->timeOfDay - 0.7))) / 0.1), 2));
	FlxSound_set_volume(self->cicada, v);
	v = (1 - Math_pow(((Number)(Math_min(AS3_NN(Weather *, self->weather)->timeOfDay, Math_abs((AS3_NN(Weather *, self->weather)->timeOfDay - 1.0)))) / 0.2), 2));
	FlxSound_set_volume(self->owls, v);
	v = (1 - Math_pow(((Number)(Math_abs((AS3_NN(Weather *, self->weather)->timeOfDay - 0.4))) / 0.25), 2));
	FlxSound_set_volume(self->birds, v);
	/* if (v > 0){ */
	/* this.cicadas.resume(); */
	/* } else { */
	/* this.cicadas.pause(); */
	/* } */
}

void PlayState_trollStats(PlayState *self, Number speed, Number health, Number jumpheight, Number jumpiness, bool big, Number confusion)
{
	AS3_SELF(self);
	self->trollMaxSpeed = speed;
	self->trollHealth = health;
	self->trollJumpHeight = jumpheight;
	self->trollJumpiness = jumpiness;
	self->trollBig = big;
	self->trollConfusion = confusion;
}

void PlayState_spawnTrolls(PlayState *self, int32_t amount)
{
	Troll *troll = NULL;
	AS3_SELF(self);
	if (self->cheatNoTrolls) {
		return;
	}
	while (amount != 0) {
		amount -= 2;
		troll = (AS3_AS((void *)FlxGroup_recycle((FlxGroup *)self->trolls, &Troll_class), Troll));
		V_FlxObject_reset(troll, 64, (Number)(((int64_t)self->groundHeight - 40)));
		List_push(AS3_NN(As3List *, self->trollsToSpawn), any_obj(troll));
		troll = (AS3_AS((void *)FlxGroup_recycle((FlxGroup *)self->trolls, &Troll_class), Troll));
		V_FlxObject_reset(troll, (Number)(((int64_t)PlayState_GAME_WIDTH - 64)), (Number)(((int64_t)self->groundHeight - 40)));
		List_push(AS3_NN(As3List *, self->trollsToSpawn), any_obj(troll));
		PlayState_updateTrollSpawn((PlayState *)self);
	}
}

void PlayState_updateTrollSpawn(PlayState *self)
{
	AS3_SELF(self);
	if (((int64_t)(List_length(AS3_NN(As3List *, self->trollsToSpawn))) > (int64_t)0) && (self->trollSpawnTimer <= 0)) {
		Troll_go((Troll *)(AS3_AS(any_to_inst(List_shift(AS3_NN(As3List *, self->trollsToSpawn))), Troll)));
		Troll_go((Troll *)(AS3_AS(any_to_inst(List_shift(AS3_NN(As3List *, self->trollsToSpawn))), Troll)));
		self->trollSpawnTimer = PlayState_MIN_TROLL_SPAWNTIME;
	}
}

void PlayState_daybreak(PlayState *self)
{
	AS3_SELF(self);
	PlayState_trollRetreat((PlayState *)self, 10);
	Coin_drop((Coin *)(AS3_AS((void *)FlxGroup_recycle((FlxGroup *)self->coins, &Coin_class), Coin)), (FlxSprite *)self->castle, (FlxObject *)self->player, false);
	if (AS3_NN(Castle *, self->castle)->stage >= 2) {
		Coin_drop((Coin *)(AS3_AS((void *)FlxGroup_recycle((FlxGroup *)self->coins, &Coin_class), Coin)), (FlxSprite *)self->castle, (FlxObject *)self->player, false);
	}
	MochiDigits_addValue((MochiDigits *)self->day, 1);
	PlayState_showCenterText((PlayState *)self, ((Utils_inited ? (void)0 : Utils_static_init()), Utils_toRoman(AS3_INT(MochiDigits_get_value(self->day)))));
	PlayState_saveProgress((PlayState *)self);
}

void PlayState_saveProgress(PlayState *self)
{
	int32_t numBeggars = 0;
	As3List *numCitizens = NULL;
	int32_t i = 0;
	As3List *wallStages = NULL;
	const char *s = NULL;
	Number _t1;
	As3List *_t2;
	int32_t _t3;
	Any _t4;
	AS3_SELF(self);
	numBeggars = FlxGroup_countLiving((FlxGroup *)self->beggars);
	numCitizens = LIST(any_num(0), any_num(0), any_num(0), any_num(0));
	for (i = 0; i < AS3_NN(FlxGroup *, self->characters)->length; i++) {
		if (!any_is_null(List_get(AS3_NN(FlxGroup *, self->characters)->members, i)) && any_to_bool((dyn_get_site(&_dx4, &PlayState_class, List_get(AS3_NN(FlxGroup *, self->characters)->members, i), "alive")))) {
			_t1 = any_to_num(List_get(numCitizens, AS3_NN(Citizen *, (AS3_AS(any_to_inst(List_get(AS3_NN(FlxGroup *, self->characters)->members, i)), Citizen)))->occupation)), List_set(numCitizens, AS3_NN(Citizen *, (AS3_AS(any_to_inst(List_get(AS3_NN(FlxGroup *, self->characters)->members, i)), Citizen)))->occupation, any_num(((+(any_to_num(List_get(numCitizens, AS3_NN(Citizen *, (AS3_AS(any_to_inst(List_get(AS3_NN(FlxGroup *, self->characters)->members, i)), Citizen)))->occupation)))) + 1))), _t1;
		}
	}
	_t2 = numCitizens, _t3 = Citizen_HUNTER, _t4 = any_add(List_get(numCitizens, Citizen_HUNTER), any_num(Math_max(0, FlxGroup_countLiving((FlxGroup *)self->archers)))), List_set(_t2, _t3, _t4);
	wallStages = List_new();
	for (i = 0; i < AS3_NN(FlxGroup *, self->walls)->length; i++) {
		List_push(AS3_NN(As3List *, wallStages), any_num(AS3_NN(Wall *, (AS3_AS(any_to_inst(List_get(AS3_NN(FlxGroup *, self->walls)->members, i)), Wall)))->stage));
	}
	s = "";
	s = AS3_CAT(s, AS3_CAT("D", as3_num_str(MochiDigits_get_value(self->day)), " "));
	s = AS3_CAT(s, AS3_CAT("A", as3_num_str(self->phase), " "));
	s = AS3_CAT(s, AS3_CAT("X", as3_num_str(AS3_INT(AS3_NN(FlxSprite *, self->player)->x)), " "));
	s = AS3_CAT(s, AS3_CAT("B", as3_num_str(numBeggars), " "));
	s = AS3_CAT(s, AS3_CAT("P", any_to_str(List_get(numCitizens, Citizen_POOR)), " "));
	s = AS3_CAT(s, AS3_CAT("F", any_to_str(List_get(numCitizens, Citizen_FARMER)), " "));
	s = AS3_CAT(s, AS3_CAT("H", any_to_str(List_get(numCitizens, Citizen_HUNTER)), " "));
	s = AS3_CAT(s, AS3_CAT("W", List_join(AS3_NN(As3List *, wallStages), ""), " "));
	s = AS3_CAT(s, AS3_CAT("C", as3_num_str(AS3_NN(Castle *, self->castle)->stage), " "));
	s = AS3_CAT(s, AS3_CAT("S", as3_num_str(AS3_NN(Shop *, (AS3_AS(any_to_inst(List_get(AS3_NN(FlxGroup *, self->shops)->members, 0)), Shop)))->supply), as3_num_str(AS3_NN(Shop *, (AS3_AS(any_to_inst(List_get(AS3_NN(FlxGroup *, self->shops)->members, 1)), Shop)))->supply), " "));
	s = AS3_CAT(s, AS3_CAT("G", as3_num_str(AS3_NN(Player *, (AS3_AS((void *)self->player, Player)))->coins)));
	FlxG_log(any_str(s));
	AS3_STORE_FIELD(const char *, self, self->savedProgress, s);
}

void PlayState_setProgress(PlayState *self, const char *s)
{
	int32_t newDay = 0;
	int32_t ph = 0;
	int32_t playerX = 0;
	int32_t numBeggars = 0;
	int32_t numPoor = 0;
	int32_t numFarmers = 0;
	int32_t numHunters = 0;
	As3List *wallStages = NULL;
	int32_t castleStage = 0;
	As3List *shopSupply = NULL;
	int32_t gold = 0;
	Citizen *c = NULL;
	int32_t i = 0;
	int32_t _t1;
	AS3_SELF(self);
	/* Parse the string */
	/* 'N1 X1 B2 P0 F0 H0 W000011 C0 G7' */
	PlayState_progressAll((PlayState *)self);
	FlxG_flash(0xFFFFFFFFu, 3, any_obj(NULL), false);
	FlxG_log(any_str(AS3_CAT("Skip to ", s)));
	newDay = AS3_INT(parseInt(any_coerce_str(List_get(RegExp_stringMatch(s, RegExp_new(any_str("D(\\d+)"), any_str(""))), 1))));
	ph = AS3_INT(parseInt(any_coerce_str(List_get(RegExp_stringMatch(s, RegExp_new(any_str("A(\\d+)"), any_str(""))), 1))));
	playerX = AS3_INT(parseInt(any_coerce_str(List_get(RegExp_stringMatch(s, RegExp_new(any_str("X(\\d+)"), any_str(""))), 1))));
	numBeggars = AS3_INT(parseInt(any_coerce_str(List_get(RegExp_stringMatch(s, RegExp_new(any_str("B(\\d+)"), any_str(""))), 1))));
	numPoor = AS3_INT(parseInt(any_coerce_str(List_get(RegExp_stringMatch(s, RegExp_new(any_str("P(\\d+)"), any_str(""))), 1))));
	numFarmers = AS3_INT(parseInt(any_coerce_str(List_get(RegExp_stringMatch(s, RegExp_new(any_str("F(\\d+)"), any_str(""))), 1))));
	numHunters = AS3_INT(parseInt(any_coerce_str(List_get(RegExp_stringMatch(s, RegExp_new(any_str("H(\\d+)"), any_str(""))), 1))));
	wallStages = RegExp_stringMatch(s, RegExp_new(any_str("W(\\d)(\\d)(\\d)(\\d)(\\d)(\\d)"), any_str("")));
	castleStage = AS3_INT(parseInt(any_coerce_str(List_get(RegExp_stringMatch(s, RegExp_new(any_str("C(\\d)"), any_str(""))), 1))));
	shopSupply = RegExp_stringMatch(s, RegExp_new(any_str("S(\\d)(\\d)"), any_str("")));
	gold = AS3_INT(parseInt(any_coerce_str(List_get(RegExp_stringMatch(s, RegExp_new(any_str("G(\\d)"), any_str(""))), 1))));
	while (FlxGroup_countLiving((FlxGroup *)self->beggars) < numBeggars) {
		FlxGroup_add((FlxGroup *)self->beggars, (FlxBasic *)Citizen_new(AS3_INT(((Number)((self->kingdomRight + self->kingdomLeft)) / 2)), 0));
	}
	AS3_NN(FlxSprite *, self->player)->x = playerX;
	FlxGroup_callAll((FlxGroup *)self->characters, "kill", true);
	FlxGroup_callAll((FlxGroup *)self->archers, "kill", true);
	while (numPoor != 0) {
		c = Citizen_new(AS3_INT(((Number)((self->kingdomRight + self->kingdomLeft)) / 2)), 0);
		Citizen_morph((Citizen *)c, Citizen_POOR);
		FlxGroup_add((FlxGroup *)self->characters, (FlxBasic *)c);
		numPoor--;
	}
	while (numFarmers != 0) {
		c = Citizen_new(AS3_INT(((Number)((self->kingdomRight + self->kingdomLeft)) / 2)), 0);
		Citizen_morph((Citizen *)c, Citizen_FARMER);
		FlxGroup_add((FlxGroup *)self->characters, (FlxBasic *)c);
		numFarmers--;
	}
	while (numHunters != 0) {
		c = Citizen_new(AS3_INT(((Number)((self->kingdomRight + self->kingdomLeft)) / 2)), 0);
		Citizen_morph((Citizen *)c, Citizen_HUNTER);
		FlxGroup_add((FlxGroup *)self->characters, (FlxBasic *)c);
		numHunters--;
	}
	for (i = 0; i < AS3_NN(FlxGroup *, self->walls)->length; i++) {
		_t1 = AS3_INT(parseInt(any_coerce_str(List_getN(wallStages, (Number)(((int64_t)i + 1)))))), Wall_buildTo((Wall *)(AS3_AS(any_to_inst(List_get(AS3_NN(FlxGroup *, self->walls)->members, i)), Wall)), _t1, true);
	}
	Shop_setSupply((Shop *)(AS3_AS(any_to_inst(List_get(AS3_NN(FlxGroup *, self->shops)->members, 0)), Shop)), AS3_INT(parseInt(any_coerce_str(List_get(shopSupply, 0)))));
	Shop_setSupply((Shop *)(AS3_AS(any_to_inst(List_get(AS3_NN(FlxGroup *, self->shops)->members, 1)), Shop)), AS3_INT(parseInt(any_coerce_str(List_get(shopSupply, 1)))));
	Castle_morph((Castle *)self->castle, castleStage);
	Player_changeCoins((Player *)(AS3_AS((void *)self->player, Player)), (int32_t)(uint32_t)(((int64_t)gold - (AS3_NN(Player *, (AS3_AS((void *)self->player, Player)))->coins))));
	self->phase = (int32_t)(uint32_t)(((int64_t)ph - 1));
	MochiDigits_setValue((MochiDigits *)self->day, (Number)(((int64_t)newDay - 1)), 0);
	PlayState_nextPhase((PlayState *)self);
	FlxGroup_callAll((FlxGroup *)self->trolls, "kill", true);
	FlxGroup_callAll((FlxGroup *)self->trollsNoCollide, "kill", true);
	FlxGroup_callAll((FlxGroup *)self->gibs, "kill", true);
}

void PlayState_trollRetreat(PlayState *self, Number delay)
{
	AS3_SELF(self);
	self->retreatDelay = delay;
	if (self->retreatDelay <= 0) {
		List_spliceDrop(AS3_NN(As3List *, self->trollsToSpawn), 0, 16777215, NULL);
		FlxGroup_callAll((FlxGroup *)self->trolls, "retreat", true);
		FlxGroup_callAll((FlxGroup *)self->trollsNoCollide, "retreat", true);
	}
}

void PlayState_pickUpCoin(PlayState *self, FlxObject *coin, FlxObject *char_)
{
	AS3_SELF(self);
	if (as3_is((void *)char_, &Player_class)) {
		Player_pickup((Player *)(AS3_AS((void *)char_, Player)), coin);
	} else if (as3_is((void *)char_, &Citizen_class)) {
		Citizen_pickup((Citizen *)(AS3_AS((void *)char_, Citizen)), coin);
	} else if (as3_is((void *)char_, &Troll_class)) {
		Troll_pickup((Troll *)(AS3_AS((void *)char_, Troll)), coin);
	}
}

void PlayState_giveTaxes(PlayState *self, FlxObject *char_, FlxObject *player)
{
	AS3_SELF(self);
	if (char_ != player) {
		Citizen_giveTaxes((Citizen *)(AS3_AS((void *)char_, Citizen)), AS3_AS((void *)player, Player));
	}
}

void PlayState_trollWall(PlayState *self, FlxObject *troll, FlxObject *wall)
{
	AS3_SELF(self);
	(FlxObject_inited ? (void)0 : FlxObject_static_init()), FlxObject_separate(troll, wall);
	V_FlxObject_hurt(wall, (AS3_NN(Troll *, (AS3_AS((void *)troll, Troll)))->big ? (2 * PlayState_TROLL_WALL_DAMAGE) : PlayState_TROLL_WALL_DAMAGE));
}

void PlayState_trollShot(PlayState *self, FlxObject *arrow, Troll *troll)
{
	AS3_SELF(self);
	if (AS3_NN(Troll *, troll)->alive && AS3_NN(FlxObject *, arrow)->exists) {
		FlxSound_proximity((FlxSound *)(FlxG_play(PlayState_HitbigSound, 1.0, false, true)), AS3_NN(FlxObject *, arrow)->x, AS3_NN(FlxObject *, arrow)->y, (FlxObject *)self->player, (Number)(FlxG_width), true);
		V_FlxBasic_kill(arrow);
		Troll_getShot((Troll *)(AS3_AS((void *)troll, Troll)));
	}
}

void PlayState_bunnyShot(PlayState *self, FlxObject *arrow, FlxObject *bunny)
{
	AS3_SELF(self);
	if (AS3_NN(FlxObject *, bunny)->alive && AS3_NN(FlxObject *, arrow)->exists) {
		FlxSound_proximity((FlxSound *)(FlxG_play(PlayState_HitSound, 1.0, false, true)), AS3_NN(FlxObject *, arrow)->x, AS3_NN(FlxObject *, arrow)->y, (FlxObject *)self->player, (Number)(FlxG_width), true);
		V_FlxBasic_kill(arrow);
		Bunny_getShot((Bunny *)(AS3_AS((void *)bunny, Bunny)), AS3_AS((void *)arrow, Arrow));
	}
}

void PlayState_trollHit(PlayState *self, FlxObject *troll, FlxObject *char_)
{
	AS3_SELF(self);
	if (as3_is((void *)char_, &Citizen_class)) {
		Citizen_hitByTroll((Citizen *)(AS3_AS((void *)char_, Citizen)), AS3_AS((void *)troll, Troll));
	}
	if ((void *)char_ == (void *)self->player) {
		Player_hitByTroll((Player *)(AS3_AS((void *)char_, Player)), AS3_AS((void *)troll, Troll));
	}
}

void PlayState_crownStolen(PlayState *self)
{
	AS3_SELF(self);
	self->gameover = true;
	self->phasesPaused = true;
	PlayState_trollRetreat((PlayState *)self, 0);
	Mouse_show((Mouse *)FlxG_mouse, NULL, 1, 0, 0);
	PlayState_showText((PlayState *)self, "No crown, no king. Game over.");
	PlayState_showText((PlayState *)self, NativeText_lang("PlayState.crownStolen#2", "Click to continue or wait to enter highscore."));
	PlayState_showText((PlayState *)self, NativeText_lang("PlayState.crownStolen#3", "Click to continue or wait to enter highscore."));
	FlxG_fade(0, 20, any_fn(self, (void *)PlayState_endGame), false);
}

void PlayState_endGame(PlayState *self)
{
	AS3_SELF(self);
	FlxG_switchState((FlxState *)GameOverState_new(AS3_INT((MochiDigits_get_value(self->day) - 1))));
}

/* === RENDERING ==// */
void PlayState_draw(PlayState *self)
{
	AS3_SELF(self);
	AS3_NN(FlxSprite *, self->darkness)->dirty = true;
	FlxSprite_fill((FlxSprite *)self->darkness, AS3_NN(Weather *, self->weather)->darknessColor);
	SUPER(FlxGroup_draw((FlxGroup *)self));
	ColorMatrix_applyFilter((ColorMatrix *)(AS3_NN(Weather *, self->weather)->ambientTransform), AS3_NN(FlxCamera *, FlxG_camera)->buffer);
}

void PlayState_showCoins(PlayState *self)
{
	int32_t c = 0;
	AS3_SELF(self);
	c = AS3_NN(Player *, (AS3_AS((void *)self->player, Player)))->coins;
	Coinsack_show((Coinsack *)self->sack, c);
}

void PlayState_showText(PlayState *self, const char *t)
{
	FlxText *_t1;
	Any _t2;
	AS3_SELF(self);
	if (t != NULL) {
		AS3_STORE_FIELD(As3List *, self, self->textQueue, List_concat(AS3_NN(As3List *, self->textQueue), any_obj(as3_str_split(AS3_NN(const char *, t), "\n", 0x7fffffff))));
	}
	if (((int64_t)(List_length(AS3_NN(As3List *, self->textQueue))) > (int64_t)0) && (self->textTimeout <= 0)) {
		_t1 = self->text, FlxText_set_text(_t1, any_coerce_str((_t2 = List_shift(AS3_NN(As3List *, self->textQueue)))));
		AS3_NN(FlxText *, self->text)->visible = true;
		self->textTimeout = Math_max(PlayState_TEXT_MIN_TIME, (PlayState_TEXT_READ_SPEED * as3_strlen(AS3_NN(const char *, FlxText_get_text(self->text)))));
	}
}

void PlayState_showCenterText(PlayState *self, const char *t)
{
	AS3_SELF(self);
	FlxText_set_text(self->centerText, t);
	AS3_NN(FlxText *, self->centerText)->visible = true;
	FlxSprite_set_alpha((FlxSprite *)self->centerText, 0.999);
}

void PlayState_panTo(PlayState *self, FlxSprite *o, Number duration, Number lead)
{
	AS3_SELF(self);
	self->cameraTimeout = duration;
	CameraTarget_set_target(self->cameraTarget, o);
	AS3_NN(CameraTarget *, self->cameraTarget)->lead = lead;
}

bool PlayState_inited;
/* the statements written in the class body (outside any function) */
static void PlayState_static_block(void)
{
	(void)&Reed_class;
	(void)&Castle_class;
	(void)&Treeline_class;
	(void)&Farmland_class;
	(void)&Wall_class;
	(void)&Torch_class;
	(void)&Shop_class;
	(void)&Firefly_class;
}

void PlayState_static_init(void)
{
	if (PlayState_inited)
		return;
	PlayState_inited = true;
	PlayState_static_block();
}
