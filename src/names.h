/*
 *    Name:        names.h
 *    Description: the game's own numbers by name: what the state keeps in players, objects and modes
 */
#ifndef SONIC_NAMES_H
#define SONIC_NAMES_H

/* A player's character */
enum character
{
	CHARACTER_SONIC = 0,
	CHARACTER_RAY = 1,
	CHARACTER_MIGHTY = 2,
};

/* player->state: what the player is doing (player_run_state) */
enum player_state
{
	PLAYER_STANDING = 0,
	PLAYER_WALKING = 1,
	PLAYER_FALLING = 2,
	PLAYER_INACTIVE = 3,
	PLAYER_JUMPING = 4,
	PLAYER_TEETERING = 5,
	PLAYER_FALLING_OFF_EDGE = 6,
	PLAYER_OVER_EDGE = 7,
	PLAYER_DROPPING = 8,
	PLAYER_FALLING_INTO_PIT = 9,
	PLAYER_CLIMBING = 10,
	PLAYER_WAITING_TO_JOIN = 11,
	PLAYER_SKIDDING = 12,
	PLAYER_HURT = 13,
	PLAYER_BOUNCING = 14,
	PLAYER_LAUNCHED = 15,
	PLAYER_LAUNCHED_2 = 16,
	PLAYER_LAUNCHED_3 = 17,
	PLAYER_LAUNCHED_4 = 18,
	PLAYER_RUNNING = 19,
	PLAYER_RUNNING_FAST = 20,
	PLAYER_HELD = 21,
	PLAYER_DYING = 22,
	PLAYER_HOPPING = 23,
	PLAYER_STAGE_SCENE = 24,
	PLAYER_SCENE_THROWN = 25,
	PLAYER_INACTIVE_2 = 26,
	PLAYER_SHORT_ANIMATION = 27,
	PLAYER_OPENING_SCENE = 28,
	PLAYER_STUCK = 29,
	PLAYER_INTRO_TURN = 30,
	PLAYER_BLOWN_AWAY = 31,
	PLAYER_TUMBLING = 32,
	PLAYER_STAGE_EXIT = 33,
	PLAYER_IN_ZONE = 34,
	PLAYER_CONTINUE = 35,
	PLAYER_OUT_OF_GAME = 36,
	PLAYER_FLOOR_8_SEQUENCE = 37,
	PLAYER_PULLED = 38,
	PLAYER_CLIMBING_OBJECT = 39,
	PLAYER_SWEPT_AWAY = 40,
	PLAYER_TRIPPED = 41,
	PLAYER_ENTERING_STAGE = 42,
	PLAYER_FINAL_STAGE = 43,
	PLAYER_STUCK_ON_OBJECT = 44,
	PLAYER_HELD_STILL = 45,
	PLAYER_GAME_OVER = 46,
	PLAYER_STUNNED = 47,
	PLAYER_CAUGHT = 48,
	PLAYER_CARRIED_OFF = 49,
	PLAYER_TRAPPED = 50,
	PLAYER_SINKING = 51,
	PLAYER_CHOOSING_CHARACTER = 52,
	PLAYER_RIDING = 53,
	PLAYER_KNOCKED_OFF = 54,
	PLAYER_NOT_PLAYING = 55,
	PLAYER_STAGE_B_SEQUENCE = 56,
	PLAYER_YOU_FAILED = 57,
	PLAYER_MOVING_2 = 58,
	PLAYER_STANDING_2 = 59,
};

/* player->entry_status and game->player_status: where a player stands in the game */
enum player_status
{
	STATUS_OUT = 0,
	STATUS_LAST_HEALTH = 1,    /* out of health */
	STATUS_CONTINUE = 2,
	STATUS_RANKING = 3,
	STATUS_JOINING = 4,
	STATUS_IN_PLAY = 128,
	STATUS_ENTERING = 129,
	STATUS_WAITING = 130,
	STATUS_PLAYING = 255,
};

/* game->game_mode: what a frame of the game runs (run_game_mode) */
enum game_mode
{
	GAME_MODE_START_GAME = 0,
	GAME_MODE_INTRO = 1,
	GAME_MODE_START_STAGE = 2,
	GAME_MODE_PLAY = 3,
	GAME_MODE_MAP = 4,
	GAME_MODE_PLAY_5 = 5,
	GAME_MODE_PLAY_6 = 6,
	GAME_MODE_GAME_OVER = 7,
	GAME_MODE_STAGE_SELECT = 8,
	GAME_MODE_SCROLL_ONLY = 9,
	GAME_MODE_STAGE_05_SWITCH = 10,
	GAME_MODE_STAGE_05_SWITCH_B = 11,
	GAME_MODE_STAGE_04_QUAKES = 12,
	GAME_MODE_STAGE_08_RUSH = 13,
	GAME_MODE_CONTINUE = 14,
	GAME_MODE_MESSAGES = 15,
	GAME_MODE_STAGE_06_OPENING = 16,
	GAME_MODE_SCREEN_WIPE = 17,
	GAME_MODE_STAGE_09_DRIFT = 18,
	GAME_MODE_STAGE_09_WIPE = 19,
	GAME_MODE_STAGE_09_SPEECH = 20,
	GAME_MODE_STAGE_03_END = 21,
	GAME_MODE_SCROLL_HELD = 22,
	GAME_MODE_STAGE_CLEAR = 23,
	GAME_MODE_ENDING = 24,
	GAME_MODE_ROPE_BRIDGE = 25,
	GAME_MODE_STAGE_08_SCRIPT = 26,
	GAME_MODE_CHARACTER_SELECT = 27,
	GAME_MODE_STAGE_08_RIDE = 28,
	GAME_MODE_RESULTS = 29,
	GAME_MODE_STAGE_CHANGE = 30,
	GAME_MODE_ESCAPE = 31,
	GAME_MODE_YOU_FAILED = 32,
	GAME_MODE_NEW_GAME = 33,
};

/* game->system_mode: the screen the game is in */
enum system_mode
{
	SYSTEM_MODE_WARNING = 0,
	SYSTEM_MODE_IDLE = 1,
	SYSTEM_MODE_RANKING = 2,
	SYSTEM_MODE_TITLE = 3,
	SYSTEM_MODE_DEMO_1 = 4,
	SYSTEM_MODE_DEMO_2 = 5,
	SYSTEM_MODE_GAME = 6,
	SYSTEM_MODE_WAIT = 7,
};

/* game->scroll_mode: how the camera moves */
enum scroll_mode
{
	SCROLL_AT_SPEED = 0,
	SCROLL_STOPPED = 1,
	SCROLL_PAUSED = 2,
	SCROLL_SLOWING = 3,
	SCROLL_SPEEDING_UP = 4,
	SCROLL_LOCK_FLOOR_BLOCKS = 5,
	SCROLL_UNLOCK_FLOOR_BLOCKS = 6,
	SCROLL_FOLLOW_PLAYERS = 7,
	SCROLL_FOLLOW_PLAYERS_2 = 8,
};

/* object->kind: what a player that touches the object meets */
enum contact_kind
{
	CONTACT_RING = 3,
	CONTACT_CRAWLER = 4,           /* hurts: crawlers, door rollers, spear traps */
	CONTACT_SOLID = 5,
	CONTACT_CATAPULT = 6,
	CONTACT_CATAPULT_HIGH = 7,
	CONTACT_GRAB = 8,              /* holds a jumping player */
	CONTACT_HEAVY = 9,
	CONTACT_VINE = 10,
	CONTACT_PADDED_WALL = 11,
	CONTACT_SOLID_STURDY = 12,
	CONTACT_CRAWLER_SHELL = 13,
	CONTACT_FENCE_POST = 14,
	CONTACT_HAZARD_2 = 15,         /* 15 and 16 hurt; nothing in the code gives them */
	CONTACT_HAZARD_3 = 16,
	CONTACT_PROPPED_BOARD = 17,
	CONTACT_SPIKE_PANEL = 18,
	CONTACT_FIRE_BLAST = 19,
	CONTACT_FLAME = 20,
	CONTACT_ELECTRIC_POLE = 21,
	CONTACT_TREADMILL = 22,
	CONTACT_FIREBALL = 23,
	CONTACT_ROLLER = 24,
	CONTACT_MOVING_BOX = 25,
	CONTACT_ROD_HANDLE = 26,
	CONTACT_SINKHOLE_EDGE = 27,
	CONTACT_QUICKSAND = 28,
	CONTACT_SINKHOLE_RIM = 29,
	CONTACT_TORNADO = 30,
	CONTACT_WHIRLWIND = 31,
	CONTACT_CRATE = 32,
	CONTACT_RAM_TARGET = 33,
	CONTACT_FIRE_SPAWNER = 34,
	CONTACT_LID_TRAP = 35,
	CONTACT_HURT_IN_PLACE = 36,    /* hurts without pushing: eels, centipedes, mines, spike gates */
	CONTACT_GRIP = 37,
	CONTACT_RISING_SAW = 38,
	CONTACT_GEYSER = 39,
	CONTACT_ICICLE = 40,
	CONTACT_GEYSER_FRONT = 41,
	CONTACT_RING_2 = 42,           /* a second ring; nothing in the code gives it */
};

/* A floor block's type: what it does to who stands on it */
enum floor_type
{
	FLOOR_PLAIN = 0,
	FLOOR_PLATFORM = 1,       /* the edge of a platform */
	FLOOR_CLIMB_WALL = 2,
	FLOOR_SLOW = 4,           /* running, jumps and falls are slowed; walls turn the player along */
	FLOOR_PUSHING = 5,        /* pushes, unless the player hops */
	FLOOR_SPRING = 6,         /* the player hops on it */
	FLOOR_SLIPPERY = 7,       /* ice: slow to speed up and to stop; some of it carries or pushes */
	FLOOR_MIRROR = 8,
	FLOOR_SHORT_SLIDE = 9,    /* a short slide before falling off its edge; the shadow flickers */
	FLOOR_QUICKSAND = 10,
	FLOOR_LIQUID = 11,
	FLOOR_CONVEYOR = 12,      /* a moving floor: it takes the player along y */
	FLOOR_DEEP = 13,
};

/* Sounds and voices (play_sound, queue_sound) */
enum sound_id
{
	/* music */
	SOUND_MUSIC_STAGES_B_TO_F = 0,   /* stage_start_sounds: stages 0, 2, 0xB-0xF, 0x11, 0x12 */
	SOUND_MUSIC_STAGE_3 = 1,         /* stage_start_sounds: stages 1, 3, 7 */
	SOUND_MUSIC_STAGES_4_8 = 2,      /* stage_start_sounds: stages 4, 8 */
	SOUND_MUSIC_MAP = 3,             /* game_mode_map */
	SOUND_MUSIC_STAGES_5_6 = 4,      /* stage_start_sounds: stages 5, 6 */
	SOUND_MUSIC_STAGE_CLEAR = 123,   /* make_clear_banners */
	SOUND_MUSIC_ESCAPE = 124,        /* run_escape_alarm */
	SOUND_MUSIC_STAGE_A = 125,       /* stage_start_sounds: stage 0xA */
	SOUND_MUSIC_STAGES_9_10 = 129,   /* stage_start_sounds: stages 9, 0x10 */
	SOUND_MUSIC_ENDING = 130,        /* ending_music_play */

	/* effects */
	SOUND_CRASH = 6,                 /* spiked_roller_crash_into_machine, update_stage_05_event */
	SOUND_EXPLOSION = 7,             /* explode_object, electric_pole_explode, roller charge and burst, boulder
	                                    drop, fire wall, fire trench, lava rock, spike gate beam, ending blast */
	SOUND_SAW = 8,                   /* saw_blade_update */
	SOUND_FIRE = 9,                  /* machine_fire_hiss, bridge plank and fire climb, ending horizon blast */
	SOUND_BLAST = 10,                /* opening machine landing, fire vent, seesaw boulder, geysers, saw blade
	                                    start, stage_04_second_quake, ending tower blast */
	SOUND_RUMBLE = 11,               /* spiked roller, stage 6 lightning, propeller machine, ending debris */
	SOUND_GATE_MOVE = 12,            /* treadmill_gate_update */
	SOUND_CRUMBLE = 13,              /* crumbling floor, roller sinking, spiked press, burning boulder, falling
	                                    grate */
	SOUND_EARTHQUAKE = 15,           /* quakes, boulder_roll, ice platform turning, sinkholes, fireball thrown */
	SOUND_FLOW = 16,                 /* lava flow, waterfall */
	SOUND_SAND_BREAKS = 17,                   /* sand_block_break, lid_trap_update */
	SOUND_WIND = 18,                   /* tornado_move_at_speed, geyser_front_rise_sound */
	SOUND_RING = 19,                 /* rings */
	SOUND_ICE_SHAKE = 20,            /* ice_floor_block_update: stood on */
	SOUND_SLIP = 22,                 /* let_go_of_edge, stage 4 exit, scene_shrink_away, mine_fall into water */
	SOUND_SHOCK = 24,                /* start_shock */
	SOUND_ALARM = 25,                /* escape_alarm_flash */
	SOUND_SPEARS = 27,                   /* spear trap out, stage clear banner breaking into letters */
	SOUND_KNOCKED_OFF = 29,          /* player_knocked_off_start, catapult_launch */
	SOUND_CLANK = 30,                   /* flame machine hit, treadmill gate landing, close_stage_06_jaws,
	                                    stage_map_sounds_2 */
	SOUND_JUMP = 31,                 /* player_animate_jumping */
	SOUND_LANDING = 32,              /* landings (hurt, tumbling), roller and boulder dropping in, bridge swing,
	                                    mine on the bottom, exit gate, character chooser */
	SOUND_HIT = 33,                  /* hurt knockback, trap, flame machine, bouncing fireball, cage bar, map
	                                    Eggman gesture */
	SOUND_STUCK = 35,                /* stuck in place or on an object */
	SOUND_UNDERWATER_EXPLOSION = 36, /* bubble columns, mines, eel pieces */
	SOUND_BOUNCE = 37,               /* begin_bounce, spike_panel_update */
	SOUND_SKID = 39,                 /* player_animate_skidding */
	SOUND_BREAK_OFF = 40,            /* rope bridge plank falling, grating step cut */
	SOUND_STAB = 41,                   /* icicle stabbed, barred gate closing */
	SOUND_ICE_FALL = 42,             /* ice_floor_block_update: it falls */
	SOUND_BREAK_FREE = 43,           /* shaking free */
	SOUND_COIN = 127,                /* update_coins, queue_coin_sound, spawn_gauge_ring */
	SOUND_TALLY_TICK = 131,          /* ring_tally_ticker_update */
	SOUND_YOU_FAILED = 133,          /* game_mode_you_failed */
	SOUND_SPLASH = 135,              /* going under, sinking */
	SOUND_TALLY_BONUS = 136,         /* update_ring_tally_panel: bonus */
	SOUND_TALLY_NO_BONUS = 137,      /* update_ring_tally_panel: no bonus */

	/* Sonic's voice */
	SOUND_SONIC_SCREAM = 47,         /* a cry, swept away, dropped from a climb */
	SOUND_SONIC_STRUGGLE = 53,       /* caught in quicksand, shaking free */
	SOUND_SONIC_CRY = 54,            /* thrown or carried off, pulled, sinking, scene surprise */
	SOUND_SONIC_TEETER = 56,         /* start_teetering, floor 8 float */
	SOUND_SONIC_SCREEN_EDGE = 57,    /* keep_player_on_screen */
	SOUND_SONIC_TUMBLE = 58,         /* tumbling, blown away */
	SOUND_SONIC_CAGED = 63,          /* spiked_press_update */
	SOUND_SONIC_OVER_EDGE = 71,      /* over an edge, tripped */
	SOUND_SONIC_VOICE_48 = 72,       /* pulled skid, character chooser, ring tally bonus */
	SOUND_SONIC_JOIN = 80,           /* player_reset: joining; character chooser */
	SOUND_SONIC_CHOSEN = 83,         /* character chooser */
	SOUND_SONIC_HURT = 85,           /* hurt knockback, knocked off */
	SOUND_SONIC_DROP = 87,           /* floor 8 drop in */
	SOUND_SONIC_STAGE_B = 88,        /* stage_b_walk_on */
	SOUND_SONIC_RESTART = 93,        /* player_reset: back after a loss; character chooser */
	SOUND_SONIC_ENTRY = 100,         /* entering a stage, climbing push */

	/* Ray's voice */
	SOUND_RAY_STRUGGLE = 49,         /* as Sonic's */
	SOUND_RAY_SCREAM = 55,
	SOUND_RAY_TEETER = 60,
	SOUND_RAY_SCREEN_EDGE = 67,
	SOUND_RAY_CRY = 70,
	SOUND_RAY_HURT = 74,
	SOUND_RAY_CHOSEN = 75,           /* character chooser */
	SOUND_RAY_STAGE_B = 78,
	SOUND_RAY_OVER_EDGE = 79,        /* over an edge, tripped, character chooser, ring tally bonus */
	SOUND_RAY_CAGED = 92,
	SOUND_RAY_TUMBLE = 97,
	SOUND_RAY_DROP = 101,
	SOUND_RAY_RESTART = 104,
	SOUND_RAY_ENTRY = 107,
	SOUND_RAY_VOICE_6D = 109,        /* pulled skid */
	SOUND_RAY_JOIN = 111,

	/* Mighty's voice */
	SOUND_MIGHTY_STRUGGLE = 61,
	SOUND_MIGHTY_CAGED = 64,
	SOUND_MIGHTY_TEETER = 68,
	SOUND_MIGHTY_VOICE_49 = 73,      /* pulled skid, character chooser */
	SOUND_MIGHTY_SCREEN_EDGE = 76,
	SOUND_MIGHTY_ENTRY = 81,
	SOUND_MIGHTY_RESTART = 82,
	SOUND_MIGHTY_CRY = 86,
	SOUND_MIGHTY_HURT = 91,
	SOUND_MIGHTY_STAGE_B = 96,
	SOUND_MIGHTY_JOIN = 98,
	SOUND_MIGHTY_OVER_EDGE = 103,    /* also dropped on floor 8, character chooser */
	SOUND_MIGHTY_VOICE_6C = 108,     /* character chooser, ring tally bonus */
	SOUND_MIGHTY_TUMBLE = 110,
	SOUND_MIGHTY_SCREAM = 119,

	/* Eggman's voice, and lines said with a message */
	SOUND_EGGMAN_LINE_30 = 48,       /* speech script, eggman_scene_talk, stage_map_sounds_3: stage 9 */
	SOUND_EGGMAN_LINE_32 = 50,       /* eggman_scene_talk */
	SOUND_VOICE_34 = 52,             /* spiked_press_ask_for_help, stage_map_sounds_3: stage 0xA */
	SOUND_EGGMAN_LINE_3B = 59,       /* speech script, stage_map_sounds_3: stage 0x10 */
	SOUND_EGGMAN_LINE_3E = 62,       /* eggman_scene_talk, stage_map_sounds_1: stages 3, 9, 0x10 (2: stage 9) */
	SOUND_EGGMAN_BOOTH = 65,         /* draw_eggman_booth, stage_map_sounds_1: stages 4, 8, 0xA */
	SOUND_EGGMAN_LINE_70 = 112,      /* stage 5's messages */
	SOUND_EGGMAN_LINE_71 = 113,      /* stage_map_sounds_3: stage 8 */
	SOUND_EGGMAN_LINE_72 = 114,      /* start_eggman_fly_away (ending) */
	SOUND_GAME_OVER_VOICE = 115,     /* game_mode_game_over, ring tally without bonus, stage_map_sounds_3:
	                                    stage 4 */
	SOUND_EGGMAN_LINE_74 = 116,      /* speech script */
	SOUND_EGGMAN_LINE_75 = 117,      /* ending_eggman_fly_in */
	SOUND_GAME_OVER_VOICE_11 = 118,  /* game_mode_game_over on stage 0x11 */
	SOUND_EGGMAN_LINE_7A = 122,      /* speech script, stage_map_sounds_3: stage 3 */

	/* commands */
	SOUND_STOP_ALL = 148,            /* every player stops */
	SOUND_STOP_VOICES = 149,         /* every voice stops: the map screen without a line, stage end, sound test */
	SOUND_RESET_MUSIC = 150,         /* init_sound, ending_music_cues */
};

/* object->flags */
#define FLAG_AIM_AT_ONCE      0x1u    /* player on a path: the next aim turns its heading too */
#define FLAG_BOX              0x2u    /* touched by its box, not by its circle */
#define FLAG_TOUCHED          0x4u    /* a contact this frame: touched_by */
#define FLAG_ON_PLATFORM      0x8u
#define FLAG_WAS_ON_PLATFORM  0x10u    /* on one the frame before */
#define FLAG_IN_WALL          0x20u
#define FLAG_ATTACKING        0x40u    /* hurts or breaks what it touches */
#define FLAG_BACKWARD         0x80u    /* the animation runs backward */
#define FLAG_AT_OBJECT_EDGE   0x100u    /* the edge it stands at is an object's */
#define FLAG_NO_CONTACT       0x200u
#define FLAG_OUT_OF_PLAY      0x400u
#define FLAG_NO_EDGE_PUSH     0x1000u    /* launched, or held by a wall or a solid: the screen's edges leave it */
#define FLAG_HOLD_HEADING     0x2000u    /* the trackball does not steer */
#define FLAG_STEP_DUE         0x4000u
#define FLAG_WALK_DUE         0x8000u
#define FLAG_SEEN_ON_SCREEN   0x800u    /* it has been inside the screen's left margin */
#define FLAG_HELD             0x10000u
#define FLAG_ON_SINKHOLE_EDGE 0x20000u    /* the ledge is the sinkhole's; no attack effect is drawn */
#define FLAG_GRIP             0x40000u    /* dropped by any contact but a grab */
#define FLAG_HIDDEN           0x80000u    /* not drawn (blinking) */
#define FLAG_BOX_BUSY         0x100000u
#define FLAG_CANNOT_BE_HELD   0x200000u
#define FLAG_GIVING_WAY       0x400000u    /* a floor stood on it starts to fall */
#define FLAG_HALTED           0x800000u
#define FLAG_UNHARMED         0x1000000u    /* a hurt that takes no health */
#define FLAG_STAGE_START      0x2000000u
#define FLAG_ON_PATH          0x4000000u    /* entering or leaving a stage by a path: may be off the screen */
#define FLAG_IN_ZONE          0x8000000u
#define FLAG_WAITING          0x10000000u
#define FLAG_BLINKING         0x20000000u    /* invulnerable */
#define FLAG_SENDS_ITS_WAY    0x40000000u    /* what touches it goes its way */
#define FLAG_IN_QUICKSAND     0x80000000u

/* player->flags (the player's own) */
#define PLAYER_FLAG_CUT_AT_FLOOR 0x1u    /* drawn only above the floor it sinks in */
#define PLAYER_FLAG_NO_TEETER    0x2u    /* at a sinkhole's rim: goes over without teetering, hanging from it */
#define PLAYER_FLAG_CAUGHT       0x4u
#define PLAYER_FLAG_NO_SHADOW    0x8u
#define PLAYER_FLAG_JOINED       0x10u
#define PLAYER_FLAG_EDGE_VOICE   0x20u
#define PLAYER_FLAG_GOT_RING     0x40u
#define PLAYER_FLAG_OVER_EDGE    0x80u

/* sprite_flags */
#define SPRITE_ANCHOR         0xFu    /* where the frame sits on its place */
#define SPRITE_ANCHOR_FEET    0x4u
#define SPRITE_ANCHOR_HANGING 0xAu
#define SPRITE_ANCHOR_VERTICAL 0xCu
#define SPRITE_FLIP_X         0x40u
#define SPRITE_FLIP_Y         0x80u
#define SPRITE_FLIPS          0xC0u
#define SPRITE_8_BITS         0x200u    /* a frame with 8 bits a pixel */

/* game->stage_init_flags: what the stage has set up already */
#define INIT_HANDLER_SPAWNS   0x1u
#define INIT_RING_ROWS        0x4u
#define INIT_BRIDGE_GROUPS    0x10u
#define INIT_WALLS            0x20u
#define INIT_STAGE_SELECT     0x40u
#define INIT_STAGE_EVENTS     0x100u
#define INIT_GROUPS           0x200u
#define INIT_PLAYER_SUMMARY   0x800u
#define INIT_LIGHTNING        0x1000u
#define INIT_INTRO            0x2000u
#define INIT_STAGE_CLEAR      0x4000u
#define INIT_MESSAGE_1_ERASED 0x8000u    /* player 1's message on the screen; 2 and 3 below */
#define INIT_CHARACTER_SELECT 0x10000u
#define INIT_STAGE_RESULTS    0x20000u
#define INIT_MESSAGE_2_ERASED 0x40000u
#define INIT_MESSAGE_3_ERASED 0x80000u

/* game->inputs and inputs_pressed */
#define INPUT_SERVICE   0x1u
#define INPUT_TEST_MOVE  0x1001u
#define INPUT_TEST_PICK 0x2002u
#define INPUT_COIN_1     0x4u
#define INPUT_COIN_2     0x8u
#define INPUT_COIN_3     0x40u
#define INPUT_1P_START  0x10u
#define INPUT_2P_START  0x20u
#define INPUT_3P_START  0x80u
#define INPUT_1P_JUMP   0x10000u
#define INPUT_2P_JUMP   0x1000000u
#define INPUT_3P_JUMP   0x40000u

/* The side of a floor block or of a ledge (player->ledge_side) */
enum side
{
	SIDE_Y_MIN = 0,
	SIDE_X_MAX = 1,
	SIDE_Y_MAX = 2,
	SIDE_X_MIN = 3,
	SIDE_NONE = 4,
};

/* side_of_box: where a place lies outside a box */
#define BOX_SIDE_HIGH_Y 0x1u
#define BOX_SIDE_LOW_Y  0x2u
#define BOX_SIDE_HIGH_X 0x4u
#define BOX_SIDE_LOW_X  0x8u

/* A floor block's type_index: the shape of the block */
enum block_type
{
	BLOCK_OBJECT_EDGE = 16,
	BLOCK_PLATFORM_EDGE = 17,
	BLOCK_TWO_DEPTHS = 29,
	BLOCK_PLATFORM_DIAGONAL = 30,
	BLOCK_PLATFORM_END = 31,
	BLOCK_CLIMB_SPLASH = 32,
	BLOCK_SINKING = 34,
	BLOCK_SINKING_TOO = 38,
};

/* The way the course or a mover goes, in quarter turns (direction >> 8). 4 is a full turn: each switch says as which it counts */
enum quarter
{
	QUARTER_Y_DOWN = 0,    /* toward smaller y */
	QUARTER_X_UP = 1,
	QUARTER_Y_UP = 2,
	QUARTER_X_DOWN = 3,
	QUARTER_FULL_TURN = 4,
};

/* The way a leader's record sends its row */
enum heading
{
	HEADING_PLUS_Y = 0,
	HEADING_MINUS_Y = 1,
	HEADING_PLUS_X = 2,
	HEADING_MINUS_X = 3,
	HEADING_PLUS_Y_TOO = 4,
};

/* The picture */
#define SCREEN_WIDTH      320
#define SCREEN_WIDTH_WIDE 416
#define SCREEN_HEIGHT     224
#define MIXER_LAYER_BLENDED   0x4000u
#define MIXER_SPRITES_BLENDED 0x8000u

/* game->fade_kind: what a fade of the mixer's colour offsets goes from or to; -1 once it has ended */
enum fade_kind
{
	FADE_TO_BLACK,
	FADE_FROM_WHITE,
	FADE_FROM_BLACK,
	FADE_TO_WHITE,
};

/* game->fade_step: where a fade is; 0 starts one */
enum fade_step
{
	FADE_STEP_SET_UP,
	FADE_STEP_RUN,
	FADE_STEP_END,
	FADE_STEP_SET_UP_2,
};

#endif
