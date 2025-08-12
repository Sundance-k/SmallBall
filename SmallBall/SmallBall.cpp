#include "pch.h"
#include "SmallBall.h"


BAKKESMOD_PLUGIN(SmallBall, "Small Ball", plugin_version, PLUGINTYPE_FREEPLAY)

std::shared_ptr<CVarManagerWrapper> _globalCvarManager;
bool smallBall_enabled = false;

void SmallBall::onLoad()
{
	_globalCvarManager = cvarManager;
	LOG("Plugin loaded!");
	// !! Enable debug logging by setting DEBUG_LOG = true in logging.h !!
	//DEBUGLOG("SmallBall debug mode enabled");

	// LOG and DEBUGLOG use fmt format strings https://fmt.dev/latest/index.html
	//DEBUGLOG("1 = {}, 2 = {}, pi = {}, false != {}", "one", 2, 3.14, true);

	cvarManager->registerNotifier("smallBall", [this](std::vector<std::string> args) {
		ballSize();
		}, "", PERMISSION_ALL);

	cvarManager->registerCvar("smallBall_enabled", "0", "Enable Small Ball", true, true, 0, true, 1, true)
		.addOnValueChanged([this](std::string oldValue, CVarWrapper cvar) {
			smallBall_enabled = cvar.getBoolValue();
		});

	cvarManager->registerCvar("smallBall_size", "1", "Adjust Ball Size", true, true, 0.1, true, 2, true);
	cvarManager->registerCvar("smallBall_type", "1", "Change Ball Type", true, true, 1, true, 14, true);


	//on freeplay load, goal reset and user ball reset
	//gameWrapper->HookEvent("Function TAGame.GameEvent_TA.ResetPickups", bind(&SmallBall::onFreeplayLoad, this, std::placeholders::_1));
	gameWrapper->HookEvent("Function TAGame.GameEvent_TA.ResetPickups", std::bind(&SmallBall::ballSize, this));

	//cvarManager->registerNotifier("my_aweseome_notifier", [&](std::vector<std::string> args) {
	//	LOG("Hello notifier!");
	//}, "", 0);

	//auto cvar = cvarManager->registerCvar("template_cvar", "hello-cvar", "just a example of a cvar");
	//auto cvar2 = cvarManager->registerCvar("template_cvar2", "0", "just a example of a cvar with more settings", true, true, -10, true, 10 );

	//cvar.addOnValueChanged([this](std::string cvarName, CVarWrapper newCvar) {
	//	LOG("the cvar with name: {} changed", cvarName);
	//	LOG("the new value is: {}", newCvar.getStringValue());
	//});

	//cvar2.addOnValueChanged(std::bind(&SmallBall::YourPluginMethod, this, _1, _2));

	// enabled decleared in the header
	//enabled = std::make_shared<bool>(false);
	//cvarManager->registerCvar("TEMPLATE_Enabled", "0", "Enable the TEMPLATE plugin", true, true, 0, true, 1).bindTo(enabled);

	//cvarManager->registerNotifier("NOTIFIER", [this](std::vector<std::string> params){FUNCTION();}, "DESCRIPTION", PERMISSION_ALL);
	//cvarManager->registerCvar("CVAR", "DEFAULTVALUE", "DESCRIPTION", true, true, MINVAL, true, MAXVAL);//.bindTo(CVARVARIABLE);
	//gameWrapper->HookEvent("FUNCTIONNAME", std::bind(&TEMPLATE::FUNCTION, this));
	//gameWrapper->HookEventWithCallerPost<ActorWrapper>("FUNCTIONNAME", std::bind(&SmallBall::FUNCTION, this, _1, _2, _3));
	//gameWrapper->RegisterDrawable(bind(&TEMPLATE::Render, this, std::placeholders::_1));


	//gameWrapper->HookEvent("Function TAGame.Ball_TA.Explode", [this](std::string eventName) {
	//	LOG("Your hook got called and the ball went POOF");
	//});
	// You could also use std::bind here
	//gameWrapper->HookEvent("Function TAGame.Ball_TA.Explode", std::bind(&SmallBall::YourPluginMethod, this);
};

void SmallBall::ballSize()
{
	LOG("Here we go (ballSize() call)");

	if (!gameWrapper->IsInFreeplay())  { return; }
	
	ServerWrapper server = gameWrapper->GetCurrentGameState();
	if (!server) { return; }
	
	BallWrapper ball = server.GetBall();
	if (!ball) { return; }
	
	CarWrapper car = gameWrapper->GetLocalCar();
	if (!car) { return; }

	if (!smallBall_enabled) { return; };

	CVarWrapper smallBall_size = cvarManager->getCvar("smallBall_size");
	if (!smallBall_size) { return; };
	float size = smallBall_size.getFloatValue();
	ball.SetBallScale(size);

};

void SmallBall::onUnload()
{
	LOG("Goodbye.................");
};