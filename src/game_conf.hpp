// CONF

// degres par frame, soit DELTA_MOVE * WINDOW_FPS degres par seconde
#define DELTA_MOVE 2

#define WINDOW_FPS 60

#define ARROW_DURATION_LIFE 10000000000
#define ARROW_DELTA_TIME 0.05
#define ARROW_RATE_MOVE_TIME 0.2
#define ARROW_MAX_STEP_PER_UPDATE 5

#define VIEWFINDER_MAX_POWER 200

// diviseur : plus la valeur est petite, plus la gravite est forte
#define PLANET_RATE_GRAVITY 10

// MACRO

#define ABS(a) (a < 0? -a : a)
