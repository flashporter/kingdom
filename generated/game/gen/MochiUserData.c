/* mochi/as3/MochiUserData.as (translated by as2c: do not edit, fix the tool) */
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

Number MochiUserData_MAX_USER_ID_LENGTH = 36;
Number MochiUserData_MAX_KEY_LENGTH = 20;
Number MochiUserData_ERROR_CALLBACK_TIMEOUT = 100;

static const GameVT MochiUserData_gvt = {
	.EventDispatcher_addEventListener = (void *)EventDispatcher_addEventListener,
	.EventDispatcher_removeEventListener = (void *)EventDispatcher_removeEventListener,
	.EventDispatcher_eventParent = (void *)EventDispatcher_eventParent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)EventDispatcher_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)EventDispatcher_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef MochiUserData_gcRefs[] = {
	{(uint16_t)offsetof(MochiUserData, _listeners), 1},
	{(uint16_t)offsetof(MochiUserData, _dispatchTarget), 1},
	{(uint16_t)offsetof(MochiUserData, _loader), 0},
	{(uint16_t)offsetof(MochiUserData, key), 0},
	{(uint16_t)offsetof(MochiUserData, data), 1},
	{(uint16_t)offsetof(MochiUserData, error), 0},
	{(uint16_t)offsetof(MochiUserData, operation), 0},
	{(uint16_t)offsetof(MochiUserData, callback), 1},
	{(uint16_t)offsetof(MochiUserData, userid), 0},
	{(uint16_t)offsetof(MochiUserData, errorCode), 0},
	{(uint16_t)offsetof(MochiUserData, enc), 0},
	{(uint16_t)offsetof(MochiUserData, dec), 0},
};
const As3Class MochiUserData_class = {
	"MochiUserData", &EventDispatcher_class, NULL,
	.gvt = &MochiUserData_gvt,
	.gcRefs = MochiUserData_gcRefs,
	.gcRefCount = 12,
};

MochiUserData *MochiUserData_new(const char *key, Any callback, const char *userid)
{
	if (!MochiUserData_inited)
		MochiUserData_static_init();
	MochiUserData *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &MochiUserData_class;
	EventDispatcher_fields((EventDispatcher *)self);
	AS3_STORE_FIELD(const char *, self, self->key, NULL);
	AS3_STORE_WB_ANY(self->data, any_obj(NULL));
	AS3_STORE_FIELD(Event *, self, self->error, NULL);
	AS3_STORE_FIELD(const char *, self, self->operation, NULL);
	AS3_STORE_WB_ANY(self->callback, any_obj(NULL));
	AS3_STORE_FIELD(const char *, self, self->userid, NULL);
	self->isError = false;
	AS3_STORE_FIELD(const char *, self, self->errorCode, NULL);
	MochiUserData_ctor(self, key, callback, userid);
	return self;
}

void MochiUserData_ctor(MochiUserData *self, const char *key, Any callback, const char *userid)
{
	AS3_STORE_FIELD(Base64Encoder *, self, self->enc, Base64Encoder_new());
	AS3_STORE_FIELD(Base64Decoder *, self, self->dec, Base64Decoder_new());
	SUPER(EventDispatcher_ctor((EventDispatcher *)self, NULL));
	AS3_STORE_FIELD(const char *, self, self->key, key);
	AS3_STORE_WB_ANY(self->callback, callback);
	AS3_STORE_FIELD(const char *, self, self->userid, userid);
}

As3Bytes *MochiUserData_serialize(MochiUserData *self, Any obj)
{
	As3Bytes *arr = NULL;
	AS3_SELF(self);
	arr = As3Bytes_new();
	AS3_NN(As3Bytes *, arr)->objectEncoding = ObjectEncoding_AMF3;
	As3Bytes_writeObject(arr, obj);
	As3Bytes_compress(arr, NULL);
	return arr;
	return NULL;
}

Any MochiUserData_deserialize(MochiUserData *self, As3Bytes *arr)
{
	AS3_SELF(self);
	AS3_NN(As3Bytes *, arr)->objectEncoding = ObjectEncoding_AMF3;
	As3Bytes_uncompress(arr, NULL);
	return As3Bytes_readObject(arr);
	return ANY_UNDEF;
}

const char *MochiUserData_base64encode(MochiUserData *self, As3Bytes *arr)
{
	AS3_SELF(self);
	Base64Encoder_encodeBytes((Base64Encoder *)self->enc, arr, 0, 0);
	return List_join(AS3_NN(As3List *, as3_str_split(AS3_NN(const char *, Base64Encoder_drain((Base64Encoder *)self->enc)), "\n", 0x7fffffff)), "");
	return NULL;
}

As3Bytes *MochiUserData_base64decode(MochiUserData *self, const char *str)
{
	AS3_SELF(self);
	Base64Decoder_decode((Base64Decoder *)self->dec, str);
	return Base64Decoder_toByteArray((Base64Decoder *)self->dec);
	return NULL;
}

void MochiUserData_request(MochiUserData *self, const char *volatile _operation, As3Bytes *volatile _data)
{
	const char *volatile api_url = NULL;
	const char *volatile api_token = NULL;
	URLVariables *volatile args = NULL;
	URLRequest *volatile req = NULL;
	URLRequest *_t1;
	Any _t2;
	const char *_t4;
	AS3_SELF(self);
	AS3_STORE_FIELD(const char *, self, self->operation, _operation);
	api_url = ((MochiSocial_inited ? (void)0 : MochiSocial_static_init()), MochiSocial_getAPIURL());
	api_token = ((MochiSocial_inited ? (void)0 : MochiSocial_static_init()), MochiSocial_getAPIToken());
	if ((api_url == NULL) || (api_token == NULL)) {
		MochiUserData_errorHandler((MochiUserData *)self, IOErrorEvent_new(IOErrorEvent_IO_ERROR, false, false, "not logged in", 0));
		return;
	}
	AS3_STORE_FIELD(URLLoader *, self, self->_loader, URLLoader_new(NULL));
	args = URLVariables_new(NULL);
	dyn_set_site(&_dx1, &MochiUserData_class, any_obj(args), "op", any_str(_operation));
	dyn_set_site(&_dx2, &MochiUserData_class, any_obj(args), "key", any_str(self->key));
	req = URLRequest_new(AS3_CAT(((MochiSocial_inited ? (void)0 : MochiSocial_static_init()), MochiSocial_getAPIURL()), "/", "MochiUserData?", URLVariables_toString((URLVariables *)args)));
	AS3_STORE_FIELD(const char *, AS3_NN(URLRequest *, req), AS3_NN(URLRequest *, req)->method, URLRequestMethod_POST);
	AS3_STORE_FIELD(const char *, AS3_NN(URLRequest *, req), AS3_NN(URLRequest *, req)->contentType, "application/x-mochi-userdata");
	_t1 = req, AS3_STORE_FIELD(As3List *, AS3_NN(URLRequest *, _t1), AS3_NN(URLRequest *, _t1)->requestHeaders, (_t2 = any_obj(URLRequestHeader_new("x-mochi-services-version", ((MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_getVersion()))), LIST(_t2, any_obj(URLRequestHeader_new("x-mochi-api-token", api_token)))));
	AS3_STORE_WB_ANY(AS3_NN(URLRequest *, req)->data, any_obj(_data));
	AS3_STORE_WB(const char *, AS3_NN(URLLoader *, self->_loader)->dataFormat, URLLoaderDataFormat_BINARY);
	V_EventDispatcher_addEventListener(self->_loader, Event_COMPLETE, any_fn(self, (void *)MochiUserData_completeHandler), false, 0, false);
	V_EventDispatcher_addEventListener(self->_loader, IOErrorEvent_IO_ERROR, any_fn(self, (void *)MochiUserData_errorHandler), false, 0, false);
	V_EventDispatcher_addEventListener(self->_loader, SecurityErrorEvent_SECURITY_ERROR, any_fn(self, (void *)MochiUserData_securityErrorHandler), false, 0, false);
	{
		As3Try _try3;
		bool _try3_pass = false;
		as3_try_enter(&_try3);
		if (setjmp(_try3.jb) == 0) {
			URLLoader_load((URLLoader *)self->_loader, req);
			as3_try_leave();
		}
		else if (as3_is(any_to_inst(_try3.error), &SecurityError_class)) {
			SecurityError *e = AS3_ANY_TO(SecurityError *, _try3.error, &SecurityError_class);
			(void)e;
			MochiUserData_errorHandler((MochiUserData *)self, (_t4 = IOErrorEvent_IO_ERROR, IOErrorEvent_new(_t4, false, false, AS3_CAT("security error: ", Error_toString((Error *)e)), 0)));
		}
		else
			_try3_pass = true; /* no catch for this error: on to the next try, after finally */
		if (_try3_pass)
			as3_throw(_try3.error);
	}
}

void MochiUserData_completeHandler(MochiUserData *self, Event *volatile event)
{
	const char *_t2;
	AS3_SELF(self);
	{
		As3Try _try1;
		bool _try1_pass = false;
		as3_try_enter(&_try1);
		if (setjmp(_try1.jb) == 0) {
			if (dyn_bool_site(&_dx3, &MochiUserData_class, AS3_NN(URLLoader *, self->_loader)->data, "length")) {
				AS3_STORE_WB_ANY(self->data, MochiUserData_deserialize((MochiUserData *)self, ((As3Bytes *)any_to_obj(AS3_NN(URLLoader *, self->_loader)->data))));
			} else {
				AS3_STORE_WB_ANY(self->data, any_obj(NULL));
			}
			as3_try_leave();
		}
		else if (as3_is(any_to_inst(_try1.error), &Error_class)) {
			Error *e = AS3_ANY_TO(Error *, _try1.error, &Error_class);
			(void)e;
			MochiUserData_errorHandler((MochiUserData *)self, (_t2 = IOErrorEvent_IO_ERROR, IOErrorEvent_new(_t2, false, false, AS3_CAT("deserialize error: ", Error_toString((Error *)e)), 0)));
			return;
		}
		else
			_try1_pass = true; /* no catch for this error: on to the next try, after finally */
		if (_try1_pass)
			as3_throw(_try1.error);
	}
	if (!any_is_null(self->callback)) {
		MochiUserData_performCallback((MochiUserData *)self);
	} else {
		EventDispatcher_dispatchEvent((EventDispatcher *)self, event);
	}
	MochiUserData_close((MochiUserData *)self);
}

void MochiUserData_errorHandler(MochiUserData *self, IOErrorEvent *event)
{
	AS3_SELF(self);
	AS3_STORE_WB_ANY(self->data, any_obj(NULL));
	AS3_STORE_FIELD(Event *, self, self->error, (Event *)event);
	if (!any_is_null(self->callback)) {
		MochiUserData_performCallback((MochiUserData *)self);
	} else {
		EventDispatcher_dispatchEvent((EventDispatcher *)self, (Event *)event);
	}
	MochiUserData_close((MochiUserData *)self);
}

void MochiUserData_securityErrorHandler(MochiUserData *self, SecurityErrorEvent *event)
{
	const char *_t1;
	AS3_SELF(self);
	MochiUserData_errorHandler((MochiUserData *)self, (_t1 = IOErrorEvent_IO_ERROR, IOErrorEvent_new(_t1, false, false, AS3_CAT("security error: ", Event_toString((Event *)event)), 0)));
}

void MochiUserData_performCallback(MochiUserData *self)
{
	AS3_SELF(self);
	{
		As3Try _try1;
		bool _try1_pass = false;
		as3_try_enter(&_try1);
		if (setjmp(_try1.jb) == 0) {
			any_callv(self->callback, 1, (Any[]){any_obj(self)});
			as3_try_leave();
		}
		else if (as3_is(any_to_inst(_try1.error), &Error_class)) {
			Error *e = AS3_ANY_TO(Error *, _try1.error, &Error_class);
			(void)e;
			As3_traceOn ? as3_trace(AS3_CAT("[MochiUserData] exception during callback: ", as3_obj_str(e))) : (void)0;
		}
		else
			_try1_pass = true; /* no catch for this error: on to the next try, after finally */
		if (_try1_pass)
			as3_throw(_try1.error);
	}
}

void MochiUserData_close(MochiUserData *self)
{
	AS3_SELF(self);
	if (self->_loader != NULL) {
		V_EventDispatcher_removeEventListener(self->_loader, Event_COMPLETE, any_fn(self, (void *)MochiUserData_completeHandler), false);
		V_EventDispatcher_removeEventListener(self->_loader, IOErrorEvent_IO_ERROR, any_fn(self, (void *)MochiUserData_errorHandler), false);
		V_EventDispatcher_removeEventListener(self->_loader, SecurityErrorEvent_SECURITY_ERROR, any_fn(self, (void *)MochiUserData_securityErrorHandler), false);
		URLLoader_close((URLLoader *)self->_loader);
		AS3_STORE_FIELD(URLLoader *, self, self->_loader, NULL);
	}
	AS3_STORE_FIELD(Event *, self, self->error, NULL);
	AS3_STORE_WB_ANY(self->callback, any_obj(NULL));
}

void MochiUserData_getEvent(MochiUserData *self)
{
	AS3_SELF(self);
	MochiUserData_request((MochiUserData *)self, "get", MochiUserData_serialize((MochiUserData *)self, any_obj(NULL)));
}

void MochiUserData_putEvent(MochiUserData *self, Any obj)
{
	AS3_SELF(self);
	MochiUserData_request((MochiUserData *)self, "put", MochiUserData_serialize((MochiUserData *)self, obj));
}

const char *MochiUserData_toString(MochiUserData *self)
{
	AS3_SELF(self);
	return AS3_CAT("[MochiUserData operation=", self->operation, " key=\"", self->key, "\" data=", any_to_str(self->data), " error=\"", as3_obj_str(self->error), "\"]");
	return NULL;
}

void MochiUserData_get(const char *key, Any callback)
{
	MochiUserData *userData = NULL;
	userData = MochiUserData_new(key, callback, "");
	MochiUserData_getEvent((MochiUserData *)userData);
}

void MochiUserData_put(const char *key, Any obj, Any callback)
{
	MochiUserData *userData = NULL;
	userData = MochiUserData_new(key, callback, "");
	MochiUserData_putEvent((MochiUserData *)userData, obj);
}

void MochiUserData_onDataGet(MochiUserData *self, Any obj)
{
	As3Bytes *arr = NULL;
	MochiUserData *_t1;
	AS3_SELF(self);
	if (dyn_bool_site(&_dx4, &MochiUserData_class, obj, "error")) {
		self->isError = dyn_bool_site(&_dx5, &MochiUserData_class, obj, "error");
		AS3_STORE_FIELD(const char *, self, self->errorCode, any_coerce_str(dyn_get_site(&_dx6, &MochiUserData_class, obj, "errorCode")));
	} else {
		arr = MochiUserData_base64decode((MochiUserData *)self, any_coerce_str(dyn_get_site(&_dx7, &MochiUserData_class, obj, "data")));
		_t1 = self, AS3_STORE_WB_ANY(AS3_NN(MochiUserData *, _t1)->data, MochiUserData_deserialize((MochiUserData *)self, arr));
	}
	if (!any_is_null(self->callback)) {
		MochiUserData_performCallback((MochiUserData *)self);
	}
}

void MochiUserData_onDataPut(MochiUserData *self, Any obj)
{
	AS3_SELF(self);
	if (dyn_bool_site(&_dx8, &MochiUserData_class, obj, "error")) {
		self->isError = dyn_bool_site(&_dx9, &MochiUserData_class, obj, "error");
		AS3_STORE_FIELD(const char *, self, self->errorCode, any_coerce_str(dyn_get_site(&_dx10, &MochiUserData_class, obj, "errorCode")));
	}
	if (!any_is_null(self->callback)) {
		MochiUserData_performCallback((MochiUserData *)self);
	}
}

void MochiUserData_getData(const char *userid, const char *key, Any callback)
{
	MochiUserData *userData = NULL;
	Any o = ANY_NULL;
	userData = MochiUserData_new(key, callback, userid);
	if ((as3_strlen(AS3_NN(const char *, userid)) > MochiUserData_MAX_USER_ID_LENGTH) || (as3_strlen(AS3_NN(const char *, key)) > MochiUserData_MAX_KEY_LENGTH)) {
		AS3_NN(MochiUserData *, userData)->isError = true;
		AS3_STORE_FIELD(const char *, AS3_NN(MochiUserData *, userData), AS3_NN(MochiUserData *, userData)->errorCode, "userid or key is too long");
		pkgfn_setTimeout_call(any_fn(userData, (void *)MochiUserData_performCallback), MochiUserData_ERROR_CALLBACK_TIMEOUT, List_new());
		return;
	}
	AS3_STORE_FIELD(const char *, AS3_NN(MochiUserData *, userData), AS3_NN(MochiUserData *, userData)->operation, "get");
	o = any_obj(Dict_of(1, "key", any_str(AS3_CAT(userid, "_", key))));
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("userData_getUserData", o, any_obj(userData), any_str("onDataGet"));
}

void MochiUserData_putData(const char *userid, const char *key, Any obj, Any callback)
{
	MochiUserData *userData = NULL;
	As3Bytes *arr = NULL;
	Any o = ANY_NULL;
	Any _t1;
	userData = MochiUserData_new(key, callback, userid);
	if ((as3_strlen(AS3_NN(const char *, userid)) > MochiUserData_MAX_USER_ID_LENGTH) || (as3_strlen(AS3_NN(const char *, key)) > MochiUserData_MAX_KEY_LENGTH)) {
		AS3_NN(MochiUserData *, userData)->isError = true;
		AS3_STORE_FIELD(const char *, AS3_NN(MochiUserData *, userData), AS3_NN(MochiUserData *, userData)->errorCode, "userid or key is too long");
		pkgfn_setTimeout_call(any_fn(userData, (void *)MochiUserData_performCallback), MochiUserData_ERROR_CALLBACK_TIMEOUT, List_new());
		return;
	}
	AS3_STORE_FIELD(const char *, AS3_NN(MochiUserData *, userData), AS3_NN(MochiUserData *, userData)->operation, "put");
	arr = MochiUserData_serialize((MochiUserData *)userData, obj);
	o = (_t1 = any_str(AS3_CAT(userid, "_", key)), any_obj(Dict_of(2, "key", _t1, "data", any_str(MochiUserData_base64encode((MochiUserData *)userData, arr)))));
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("userData_putUserData", o, any_obj(userData), any_str("onDataPut"));
}

bool MochiUserData_inited;
void MochiUserData_static_init(void)
{
	if (MochiUserData_inited)
		return;
	MochiUserData_inited = true;
	EventDispatcher_static_init();
}
