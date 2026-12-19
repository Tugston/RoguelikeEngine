#include "Application.h"

#include "Logger.h"
#include "../Scene/Scene.h"
#include "../Scene/Grid.h"
#include "../Scene/SceneSettings.h"
#include "TextureAtlas.h"

#include<stdlib.h>

static EngineContext Engine_Context;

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
static bool gridVisible = false;
static Vector2f* cellPositions = NULL;
static Vector2f cellSize = { 0, 0 };
#endif

void ApplicationStart(ApplicationConfig config)
{
	SetTraceLogLevel(LOG_NONE);

	SET_ACTIVE_DIRECTORY();
	LOG_ACTIVE_DIRECTORY();

	InitWindow(config.windowSize.x, config.windowSize.y, config.applicationName);
	SetTargetFPS(config.maxFrameRate);

	Engine_Context.textureAtlas = InitializeTextureAtlas(config.textureSheetPath, config.texturePixelDimensions);

	Engine_Context.camera = (Camera2D){ 0 };
	SetupCamera(&Engine_Context.camera, config.windowSize);

	//create the scene and grid tile scalings
	Transform2f worldTrnsfrm = ZERO_TRNSFRM2_F;
	const float sceneScaleX = GlobalSceneSettings.dimensions.x * config.tileScaleFactor;
	const float sceneScaleY = GlobalSceneSettings.dimensions.y * config.tileScaleFactor;
	worldTrnsfrm.scale = (Vector2f){sceneScaleX, sceneScaleY};
	Engine_Context.scene = CreateScene(worldTrnsfrm, true);

	Log(LOG_MSG, "Application Started Successfully!\nCalling Game Start...\n--------------------------------------------");

	if (config.start)
		config.start(&Engine_Context);

	Log(LOG_MSG, "--------------------------------------------\nGame Started Successfully!");

	#ifdef EG_DEBUG
		DebugApplicationStart(config);
	#endif

	ApplicationUpdate(config);
}

#ifdef EG_DEBUG
void DebugApplicationStart(ApplicationConfig config)
{
	cellSize = Engine_Context.scene->grid->cellSize;
	Transform2f trf = Engine_Context.scene->origin;
	Log(LOG_MSG, "Scene Transform: Location(%f, %f), Rotation(%f, %f), Scale(%f, %f)", trf.location.x, trf.location.y, trf.rotation.x, trf.rotation.y, trf.scale.x, trf.scale.y);

	cellPositions = malloc(sizeof(Vector2f*) * GlobalSceneSettings.area);

	for (int i = 0; i < GlobalSceneSettings.area - 1; i++)
		cellPositions[i] = GetCellCenter(Engine_Context.scene->grid, i);
}
#endif

void ApplicationUpdate(ApplicationConfig config)
{
	while (!WindowShouldClose())
	{
		float dt = GetFrameTime();

		if (config.update)
			config.update(&Engine_Context, dt);

	#ifdef EG_DEBUG
		DebugApplicationUpdate(config, dt);
	#endif


		ApplicationDraw(config, dt);
	}
}

#ifdef EG_DEBUG
void DebugApplicationUpdate(ApplicationConfig config, float dt)
{
	if (IsKeyPressed(KEY_F1))
		freeMode = !freeMode;

	if (IsKeyPressed(KEY_TAB))
		gridVisible = !gridVisible;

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
#endif


void ApplicationDraw(ApplicationConfig config, float deltaTime)
{
	BeginDrawing();
	ClearBackground((Color){ 1, 255, 255, 255 });

	BeginMode2D(Engine_Context.camera);
	if (config.draw)
		config.draw(&Engine_Context, deltaTime);
	EndMode2D();

#ifdef EG_DEBUG
	DebugApplicationDraw(config, deltaTime);
#endif

	// engine should handle UI stuff here
	// also provide a UI function for the game, maybe?

	EndDrawing();
}

#ifdef EG_DEBUG
void DebugApplicationDraw(ApplicationConfig config, float dt)
{
	BeginMode2D(Engine_Context.camera);
	if (gridVisible)
		for (int i = 0; i < GlobalSceneSettings.area; i++)
		{
			const Texture2D atlas = Engine_Context.textureAtlas.texture;
			Rectangle destRec = (Rectangle){ cellPositions[i].x - (cellSize.x / 2), cellPositions[i].y - (cellSize.y / 2), cellSize.x, cellSize.y };
			Rectangle srcRec = (Rectangle){ 320.f - 32.f, 320.f - 32.f, 32, 32 };

			DrawTexturePro(atlas, srcRec, destRec, (Vector2) { 0.f, 0.f }, 0.f, WHITE);
		}
	DrawRectangle(0, 0, 20, 20, RED);
	EndMode2D();

	DrawRectangle(0, 0, 180, 10, BLACK);
	DrawText("Debug Build, Press F1 for Settings.", 0, 0, 8, WHITE);
}
#endif

void SetupCamera(Camera2D* camera, Vector2f offset)
{
	camera->target = (Vector2){ 0, 0 };
	camera->offset = (Vector2){offset.x / 2.f, offset.y / 2.f};
	camera->rotation = 0.f;
	camera->zoom = 0.25f;
}
