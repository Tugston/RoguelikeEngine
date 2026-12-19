#ifndef APPLICATION_H
#define APPLICATION_H

#include "TextureAtlas.h"
#include "Maths/Vector2.h"

#define DEBUG_MOVE_SPEED 125

typedef struct Scene Scene;

//add timers, one for regular time and one for callback functions
//these should be incorporated into the ECS

//start working on the tilemap but fix the scenesettings stuff all up first!

/// <summary>
/// The EngineContext contains all the engine's core systems and resources that are required in a global context. Engine contexts should only be provided to functions that require it. Because of this, the exern singleton pattern is not a viable option. Some functions should not have access to the Engine features.
/// </summary>
typedef struct EngineContext {
	Camera2D camera;
	Scene* scene;
	TextureAtlas textureAtlas;
} EngineContext;

/// <summary>
/// ApplicationConfig allows the game to provide all the customized settings required during ApplicationStart(). It also used to assign the game's operational functions in order to be called by the engine.
/// </summary>
typedef struct ApplicationConfig {
	int maxFrameRate;
	Vector2f windowSize;
	const char* applicationName;

	const char* textureSheetPath;
	UINT8 texturePixelDimensions;

	UINT32 tileScaleFactor;

	//these are all optional to provide
	void (*start)(EngineContext*);
	void (*update)(EngineContext*, float);
	void (*draw)(EngineContext*, float);
} ApplicationConfig;

/// <summary>
/// Starts the entire application by initializing and checking all of the root systems, formatting raylib, and creating a default scene. Calls the ApplicationConfig start function at the end if it is valid.
/// </summary>
/// <param name="config">The engine settings.</param>
void ApplicationStart(ApplicationConfig config);

/// <summary>
/// Loops the application for every frame and continues until the application is stopped. Stores and propogates Delta Time to any system that requires it.
/// </summary>
/// <param name="config">The engine settings.</param>
void ApplicationUpdate(ApplicationConfig config);

/// <summary>
/// The drawing handles starting the frame, ending the frame, and clearing the screen as of now. The game's draw function does not need to handle this and can just draw freely.
/// </summary>
/// <param name="config">The engine settings.</param>
/// <param name="deltaTime">Time elapsed between the current and last frame.</param>
void ApplicationDraw(ApplicationConfig config, float deltaTime);


#ifdef EG_DEBUG
void DebugApplicationStart(ApplicationConfig config);
void DebugApplicationUpdate(ApplicationConfig config, float dt);
void DebugApplicationDraw(ApplicationConfig config, float dt);
#endif

#endif
