#include "Application.h"

#include "Logger.h"
#include "../Scene/Scene.h"

static EngineContext Engine_Context;

static void LoadTextureAtlas(ApplicationConfig cnf);
static void SetupCamera(Camera2D* camera, Vector2f offset);

#ifdef EG_DEBUG
#define SET_ACTIVE_DIRECTORY() ChangeDirectory(TextFormat("%s..\\..\\..\\Game", GetApplicationDirectory()))
#define LOG_ACTIVE_DIRECTORY() Log(LOG_MSG, "Active Directory: %s..\\..\\..\\Game", GetApplicationDirectory())
#else
#define SET_ACTIVE_DIRECTORY() ChangeDirectory(GetApplicationDirectory())
#define LOG_ACTIVE_DIRECTORY() Log(LOG_MSG, GetApplicationDirectory())
#endif

#ifdef EG_DEBUG
static bool freeMode = false;
#endif

void ApplicationStart(ApplicationConfig config)
{
	SetTraceLogLevel(LOG_NONE);

	SET_ACTIVE_DIRECTORY();
	LOG_ACTIVE_DIRECTORY();

	InitWindow(config.windowSize.x, config.windowSize.y, config.applicationName);
	SetTargetFPS(config.maxFrameRate);

	LoadTextureAtlas(config);

	Engine_Context.camera = (Camera2D){ 0 };
	SetupCamera(&Engine_Context.camera, config.windowSize);

	Transform2f worldTrnsfrm = ZERO_TRNSFRM2_F;
	worldTrnsfrm.scale = (Vector2f){ 6000, 6000 };
	Engine_Context.scene = CreateScene(worldTrnsfrm, true);

	Log(LOG_MSG, "Application Started Successfully!\nCalling Game Start...\n--------------------------------------------");

	if (config.start)
		config.start(&Engine_Context);

	Log(LOG_MSG, "--------------------------------------------\nGame Started Successfully!");

	ApplicationUpdate(config);
}

void ApplicationUpdate(ApplicationConfig config)
{
	while (!WindowShouldClose())
	{
		float dt = GetFrameTime();

		if (config.update)
			config.update(&Engine_Context, dt);

	#ifdef EG_DEBUG
		DebugUpdate(config, dt);
	#endif


		ApplicationDraw(config, dt);
	}
}

void DebugUpdate(ApplicationConfig config, float dt)
{
	if (IsKeyPressed(KEY_F1))
		freeMode = !freeMode;

	if (freeMode)
	{
		if (IsKeyDown(KEY_RIGHT))
			Engine_Context.camera.offset.x -= DEBUG_MOVE_SPEED * dt;
		if (IsKeyDown(KEY_DOWN))
			Engine_Context.camera.offset.y -= DEBUG_MOVE_SPEED * dt;
		if (IsKeyDown(KEY_LEFT))
			Engine_Context.camera.offset.x += DEBUG_MOVE_SPEED * dt;
		if (IsKeyDown(KEY_UP))
			Engine_Context.camera.offset.y += DEBUG_MOVE_SPEED * dt;
	}
}

void DebugApplicationDraw(ApplicationConfig config, float dt)
{
	DrawText("Debug Build, Press F1 for Settings.", 0, 0, 8, WHITE);
}

void ApplicationDraw(ApplicationConfig config, float deltaTime)
{
	BeginDrawing();
	ClearBackground((Color){ 1, 255, 255, 255 });

	BeginMode2D(Engine_Context.camera);
	if (config.draw)
		config.draw(&Engine_Context, deltaTime);
	EndMode2D();

	// engine should handle UI stuff here
	// also provide a UI function for the game, maybe?

#ifdef EG_DEBUG
	DebugApplicationDraw(config, deltaTime);
#endif

	EndDrawing();
}

static void LoadTextureAtlas(ApplicationConfig cnf)
{
	//assign it to the engine context to be accessed anywhere in the game and designated spots in engine
	Engine_Context.textureAtlas = LoadTexture(cnf.textureSheetPath);

	if (IsTextureValid(Engine_Context.textureAtlas))
	{
		Log(LOG_MSG, "Texture Atlas successfully loaded");
		return;
	}

	Log(LOG_CRIT, "Texture Atlas failed to load");
	return;
}

void SetupCamera(Camera2D* camera, Vector2f offset)
{
	camera->target = (Vector2){ 0, 0 };
	camera->offset = (Vector2){offset.x / 2.f, offset.y / 2.f};
	camera->rotation = 0.f;
	camera->zoom = 0.25f;
}
