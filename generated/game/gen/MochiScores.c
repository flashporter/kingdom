/* mochi/as3/MochiScores.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */
static As3DynSite _dx2; /* a dynamic access's site */
static As3DynSite _dx3; /* a dynamic access's site */
static As3DynSite _dx4; /* a dynamic access's site */
static As3DynSite _dx5; /* a dynamic access's site */
static As3DynSite _dx6; /* a dynamic access's site */
static As3DynSite _dx7; /* a dynamic access's site */
static As3DynSite _dx8; /* a dynamic access's site */
static As3DynSite _dx9; /* a dynamic access's site */
static As3DynSite _dx10; /* a dynamic access's site */
static As3DynSite _dx11; /* a dynamic access's site */
static As3DynSite _dx12; /* a dynamic access's site */
static As3DynSite _dx13; /* a dynamic access's site */
static As3DynSite _dx14; /* a dynamic access's site */
static As3DynSite _dx15; /* a dynamic access's site */
static As3DynSite _dx16; /* a dynamic access's site */
static As3DynSite _dx17; /* a dynamic access's site */
static As3DynSite _dx18; /* a dynamic access's site */
static As3DynSite _dx19; /* a dynamic access's site */
static As3DynSite _dx20; /* a dynamic access's site */
static As3DynSite _dx21; /* a dynamic access's site */
static As3DynSite _dx22; /* a dynamic access's site */
static As3DynSite _dx23; /* a dynamic access's site */
static As3DynSite _dx24; /* a dynamic access's site */
static As3DynSite _dx25; /* a dynamic access's site */
static As3DynSite _dx26; /* a dynamic access's site */
static As3DynSite _dx27; /* a dynamic access's site */
static As3DynSite _dx28; /* a dynamic access's site */
static As3DynSite _dx29; /* a dynamic access's site */
static As3DynSite _dx30; /* a dynamic access's site */
static As3DynSite _dx31; /* a dynamic access's site */
static As3DynSite _dx32; /* a dynamic access's site */
static As3DynSite _dx33; /* a dynamic access's site */
static As3DynSite _dx34; /* a dynamic access's site */
static As3DynSite _dx35; /* a dynamic access's site */
static As3DynSite _dx36; /* a dynamic access's site */
static As3DynSite _dx37; /* a dynamic access's site */
static As3DynSite _dx38; /* a dynamic access's site */
static As3DynSite _dx39; /* a dynamic access's site */
static As3DynSite _dx40; /* a dynamic access's site */
static As3DynSite _dx41; /* a dynamic access's site */
static As3DynSite _dx42; /* a dynamic access's site */
static As3DynSite _dx43; /* a dynamic access's site */
static As3DynSite _dx44; /* a dynamic access's site */
static As3DynSite _dx45; /* a dynamic access's site */
static As3DynSite _dx46; /* a dynamic access's site */
static As3DynSite _dx47; /* a dynamic access's site */
static As3DynSite _dx48; /* a dynamic access's site */
static As3DynSite _dx49; /* a dynamic access's site */
static As3DynSite _dx50; /* a dynamic access's site */

typedef struct MochiScores_showLeaderboard_env MochiScores_showLeaderboard_env;
struct MochiScores_showLeaderboard_env {
	void *up;
};
static void MochiScores_fn1(MochiScores_showLeaderboard_env *_penv);
static Any MochiScores_fn1_thunk(void *_penv, int argc, const Any *argv);

Any MochiScores_onCloseHandler = {.tag = ANY_T_NULL};
Any MochiScores_onErrorHandler = {.tag = ANY_T_NULL};
const char *MochiScores_boardID;

const As3Class MochiScores_class = {
	"MochiScores", NULL, (void *(*)(void))MochiScores_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

MochiScores *MochiScores_new(void)
{
	MochiScores *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &MochiScores_class;
	MochiScores_ctor(self);
	return self;
}

void MochiScores_ctor(MochiScores *self)
{
}

void MochiScores_onClose(Any args)
{
	if ((any_to_bool(args) && any_eq(dyn_get_site(&_dx1, &MochiScores_class, args, "error"), any_bool(true))) && any_to_bool(MochiScores_onErrorHandler)) {
		if (any_is_null(dyn_get_site(&_dx2, &MochiScores_class, args, "errorCode"))) {
			dyn_set_site(&_dx3, &MochiScores_class, args, "errorCode", any_str("IOError"));
		}
		any_callv(MochiScores_onErrorHandler, 1, (Any[]){dyn_get_site(&_dx4, &MochiScores_class, args, "errorCode")});
		(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_doClose();
		return;
	}
	any_callv(MochiScores_onCloseHandler, 0, NULL);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_doClose();
}

/**
 * Method: setBoardID
 * Sets the name of the mode to use for categorizing submitted and displayed scores.  The board ID is assigned in the online interface.
 * @param   boardID: The unique string name of the mode
 */
void MochiScores_setBoardID(const char *boardID)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_warnID(boardID, true);
	MochiScores_boardID = boardID;
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("scores_setBoardID", any_obj(Dict_of(1, "boardID", any_str(boardID))), any_obj(NULL), any_obj(NULL));
}

/**
 * Method: showLeaderBoard
 * Displays the leaderboard GUI showing the current top scores.  The callback event is triggered when the leaderboard is closed.
 * @param   options object containing variables representing the changeable parameters <see: GUI Options>
 */
void MochiScores_showLeaderboard(Any options)
{
	Number n = NAN;
	const char *_t1;
	const char *_t2;
	const char *_t3;
	MochiScores_showLeaderboard_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = NULL;
	if (!any_is_null(options)) {
		dyn_delete(options, any_str("clip"));
		(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_setContainer(any_obj(NULL), true);
		/* MochiServices.stayOnTop(); */
		(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_bringToTop(NULL);
		if (!any_is_null(dyn_get_site(&_dx5, &MochiScores_class, options, "name"))) {
			if (as3_is(any_to_inst(dyn_get_site(&_dx6, &MochiScores_class, options, "name")), &TextField_class)) {
				if (any_to_num(dyn_get_site(&_dx9, &MochiScores_class, dyn_get_site(&_dx8, &MochiScores_class, dyn_get_site(&_dx7, &MochiScores_class, options, "name"), "text"), "length")) > 0) {
					dyn_set_site(&_dx12, &MochiScores_class, options, "name", dyn_get_site(&_dx11, &MochiScores_class, dyn_get_site(&_dx10, &MochiScores_class, options, "name"), "text"));
				}
			}
		}
		if (!any_is_null(dyn_get_site(&_dx13, &MochiScores_class, options, "score"))) {
			if (as3_is(any_to_inst(dyn_get_site(&_dx14, &MochiScores_class, options, "score")), &TextField_class)) {
				if (any_to_num(dyn_get_site(&_dx17, &MochiScores_class, dyn_get_site(&_dx16, &MochiScores_class, dyn_get_site(&_dx15, &MochiScores_class, options, "score"), "text"), "length")) > 0) {
					dyn_set_site(&_dx20, &MochiScores_class, options, "score", dyn_get_site(&_dx19, &MochiScores_class, dyn_get_site(&_dx18, &MochiScores_class, options, "score"), "text"));
				}
			} else if (as3_is(any_to_inst(dyn_get_site(&_dx21, &MochiScores_class, options, "score")), &MochiDigits_class)) {
				dyn_set_site(&_dx24, &MochiScores_class, options, "score", dyn_get_site(&_dx23, &MochiScores_class, dyn_get_site(&_dx22, &MochiScores_class, options, "score"), "value"));
			}
			n = any_to_num(dyn_get_site(&_dx25, &MochiScores_class, options, "score"));
			/* check if score is a numeric value */
			if (isnan((Number)n)) {
				_t1 = AS3_CAT("ERROR: Submitted score '", any_to_str(dyn_get_site(&_dx26, &MochiScores_class, options, "score")), "' will be rejected, score is 'Not a Number'"), (As3_traceOn ? as3_trace(_t1) : (void)0);
			} else if ((n == (-INFINITY)) || (n == INFINITY)) {
				_t2 = AS3_CAT("ERROR: Submitted score '", any_to_str(dyn_get_site(&_dx27, &MochiScores_class, options, "score")), "' will be rejected, score is an infinite"), (As3_traceOn ? as3_trace(_t2) : (void)0);
			} else {
				if (as3_floor(n) != n) {
					_t3 = AS3_CAT("WARNING: Submitted score '", any_to_str(dyn_get_site(&_dx28, &MochiScores_class, options, "score")), "' will be truncated"), (As3_traceOn ? as3_trace(_t3) : (void)0);
				}
				dyn_set_site(&_dx29, &MochiScores_class, options, "score", any_num(n));
			}
		}
		if (!any_is_null(dyn_get_site(&_dx30, &MochiScores_class, options, "onDisplay"))) {
			dyn_callv_site(&_dx31, &MochiScores_class, options, "onDisplay", 0, NULL);
		} else {
			if (!any_is_null(((MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_get_clip()))) {
				if (as3_is(any_to_inst(((MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_get_clip())), &MovieClip_class)) {
					dyn_callv_site(&_dx32, &MochiScores_class, ((MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_get_clip()), "stop", 0, NULL);
				} else {
					As3_traceOn ? as3_trace("Warning: Container is not a MovieClip, cannot call default onDisplay.") : (void)0;
				}
			}
		}
	} else {
		options = any_obj(Dict_new());
		if (as3_is(any_to_inst(((MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_get_clip())), &MovieClip_class)) {
			dyn_callv_site(&_dx33, &MochiScores_class, ((MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_get_clip()), "stop", 0, NULL);
		} else {
			As3_traceOn ? as3_trace("Warning: Container is not a MovieClip, cannot call default onDisplay.") : (void)0;
		}
	}
	if (!any_is_null(dyn_get_site(&_dx34, &MochiScores_class, options, "onClose"))) {
		MochiScores_onCloseHandler = dyn_get_site(&_dx35, &MochiScores_class, options, "onClose");
	} else {
		MochiScores_onCloseHandler = any_fn4(_env, (void *)MochiScores_fn1, MochiScores_fn1_thunk, 0);
	}
	if (!any_is_null(dyn_get_site(&_dx37, &MochiScores_class, options, "onError"))) {
		MochiScores_onErrorHandler = dyn_get_site(&_dx38, &MochiScores_class, options, "onError");
	} else {
		MochiScores_onErrorHandler = any_obj(NULL);
	}
	if (any_is_null(dyn_get_site(&_dx39, &MochiScores_class, options, "boardID"))) {
		if (MochiScores_boardID != NULL) {
			dyn_set_site(&_dx40, &MochiScores_class, options, "boardID", any_str(MochiScores_boardID));
		}
	}
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_warnID(any_coerce_str(dyn_get_site(&_dx41, &MochiScores_class, options, "boardID")), true);
	As3_traceOn ? as3_trace("[MochiScores] NOTE: Security Sandbox Violation errors below are normal") : (void)0;
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("scores_showLeaderboard", any_obj(Dict_of(1, "options", options)), any_obj(NULL), any_fn(NULL, (void *)MochiScores_onClose));
}

/**
 * Method: closeLeaderboard
 * Closes the leaderboard immediately
 */
void MochiScores_closeLeaderboard(void)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("scores_closeLeaderboard", any_obj(NULL), any_obj(NULL), any_obj(NULL));
}

/**
 * Method: getPlayerInfo
 * Retrieves all persistent player data that has been saved in a SharedObject. Will send to the callback an object containing key->value pairs contained in the player cookie.
 */
void MochiScores_getPlayerInfo(Any callbackObj, Any callbackMethod)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("scores_getPlayerInfo", any_obj(NULL), callbackObj, callbackMethod);
}

/**
 * Method: submit
 * Submits a score to the server using the current id and mode.
 * @param   name - the string name of the user as entered or defined by MochiBridge.
 * @param   score - the number representing a score.  Can be an integer or float.  If the score is time, send it in seconds - can be float
 * @param   callbackObj - the object or class instance containing the callback method
 * @param   callbackMethod - the string name of the method to call when the score has been sent
 */
void MochiScores_submit(Number score, const char *name, Any callbackObj, Any callbackMethod)
{
	const char *_t1;
	const char *_t2;
	const char *_t3;
	score = score;
	/* check if score is a numeric value */
	if (isnan((Number)score)) {
		_t1 = AS3_CAT("ERROR: Submitted score '", as3_num_str(score), "' will be rejected, score is 'Not a Number'"), (As3_traceOn ? as3_trace(_t1) : (void)0);
	} else if ((score == (-INFINITY)) || (score == INFINITY)) {
		_t2 = AS3_CAT("ERROR: Submitted score '", as3_num_str(score), "' will be rejected, score is an infinite"), (As3_traceOn ? as3_trace(_t2) : (void)0);
	} else {
		if (as3_floor(score) != score) {
			_t3 = AS3_CAT("WARNING: Submitted score '", as3_num_str(score), "' will be truncated"), (As3_traceOn ? as3_trace(_t3) : (void)0);
		}
		score = score;
	}
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("scores_submit", any_obj(Dict_of(2, "score", any_num(score), "name", any_str(name))), callbackObj, callbackMethod);
}

/**
 * Method: requestList
 * Requests a listing from the server using the current game id and mode. Returns an array of at most 50 score objects. Will send to the callback an array of objects [{name, score, timestamp}, ...]
 * @param   callbackObj the object or class instance containing the callback method
 * @param   callbackMethod the string name of the method to call when the score has been sent. default: "onLoad"
 */
void MochiScores_requestList(Any callbackObj, Any callbackMethod)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("scores_requestList", any_obj(NULL), callbackObj, callbackMethod);
}

/**
 * Method: scoresArrayToObjects
 * Converts the cols/rows array format retrieved from the server into an array of objects - one object for each row containing key-value pairs.
 * @param   scores the scores object received from the server
 * @return
 */
Any MochiScores_scoresArrayToObjects(Any scores)
{
	Any so = ANY_NULL;
	Number i = NAN;
	Number j = NAN;
	Any o = ANY_NULL;
	Any row_obj = ANY_NULL;
	const char *item = NULL;
	const char *param = NULL;
	uint32_t _i1;
	As3List *_l1;
	uint32_t _i2;
	As3List *_l2;
	so = any_obj(Dict_new());
	for (_l1 = any_keys(scores), _i1 = 0; _l1 != NULL && _i1 < _l1->length; _i1++) {
		item = any_coerce_str(List_get(_l1, _i1));
		if (as3_streq(any_typeof((dyn_index_in(&MochiScores_class, scores, any_str(item)))), "object")) {
			if (!any_is_null(dyn_get_site(&_dx42, &MochiScores_class, dyn_index_in(&MochiScores_class, scores, any_str(item)), "cols")) && !any_is_null(dyn_get_site(&_dx43, &MochiScores_class, dyn_index_in(&MochiScores_class, scores, any_str(item)), "rows"))) {
				dyn_index_set_in(&MochiScores_class, so, any_str(item), any_obj(List_new()));
				o = dyn_index_in(&MochiScores_class, scores, any_str(item));
				for (j = 0; j < any_to_num(dyn_get_site(&_dx45, &MochiScores_class, dyn_get_site(&_dx44, &MochiScores_class, o, "rows"), "length")); j++) {
					row_obj = any_obj(Dict_new());
					for (i = 0; i < any_to_num(dyn_get_site(&_dx47, &MochiScores_class, dyn_get_site(&_dx46, &MochiScores_class, o, "cols"), "length")); i++) {
						dyn_index_set_in(&MochiScores_class, row_obj, dyn_index_in(&MochiScores_class, dyn_get_site(&_dx49, &MochiScores_class, o, "cols"), any_num(i)), dyn_index_in(&MochiScores_class, dyn_index_in(&MochiScores_class, dyn_get_site(&_dx48, &MochiScores_class, o, "rows"), any_num(j)), any_num(i)));
					}
					dyn_callv_site(&_dx50, &MochiScores_class, dyn_index_in(&MochiScores_class, so, any_str(item)), "push", 1, (Any[]){row_obj});
				}
			} else {
				dyn_index_set_in(&MochiScores_class, so, any_str(item), any_obj(Dict_new()));
				for (_l2 = any_keys(dyn_index_in(&MochiScores_class, scores, any_str(item))), _i2 = 0; _l2 != NULL && _i2 < _l2->length; _i2++) {
					param = any_coerce_str(List_get(_l2, _i2));
					dyn_index_set_in(&MochiScores_class, dyn_index_in(&MochiScores_class, so, any_str(item)), any_str(param), dyn_index_in(&MochiScores_class, dyn_index_in(&MochiScores_class, scores, any_str(item)), any_str(param)));
				}
			}
		} else {
			dyn_index_set_in(&MochiScores_class, so, any_str(item), dyn_index_in(&MochiScores_class, scores, any_str(item)));
		}
	}
	return so;
	return ANY_NULL;
}

void MochiScores_static_init(void)
{
}

static void MochiScores_fn1(MochiScores_showLeaderboard_env *_penv)
{
	(void)_penv;
	if (as3_is(any_to_inst(((MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_get_clip())), &MovieClip_class)) {
		dyn_callv_site(&_dx36, &MochiScores_class, ((MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_get_clip()), "play", 0, NULL);
	} else {
		As3_traceOn ? as3_trace("Warning: Container is not a MovieClip, cannot call default onClose.") : (void)0;
	}
}

static Any MochiScores_fn1_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	MochiScores_fn1(_penv);
	return ANY_UNDEF;
}

