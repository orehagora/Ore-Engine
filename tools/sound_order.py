"""Writes library/titles/SOUND_ORDER.md and library/titles/sounds_needed.json: the sounds every game breakdown needs, ranked by
how many games ask, each marked as covered by a file in assets/sounds/ or "to be made". Requests come from (a) breakdown lines
that talk about sound or music (keyword sort) and (b) the mechanics each game needs (library/titles/mechanics_needed.json),
mapped to sound events by the rules below. Reading only; makes no sound. Run from anywhere: python tools/sound_order.py"""
import glob, json, os, re
from local_paths import local_path
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
rd = lambda p: open(os.path.join(ROOT, p), encoding='utf-8').read()
# the owner's style reference set (motion-sound-voice.md): read for counts only, never copied, named or listed
REF_CATALOG = os.path.join(local_path('SOUND_LIBRARY', 'sound-library'), 'catalog.json')

# ---------------------------------------------------------------- sound events
# id: (table, kind, what it must sound like, existing ids that cover it, keyword regex for sound lines and reference titles)
S, M = 'sfx', 'music'
EV = {
 # movement
 'footstep':       (S, 'movement', 'soft dry step per surface (grass, stone, wood), four variations each', ('footstep_grass', 'footstep_stone', 'footstep_wood'), r'footsteps?|steps?\b'),
 'footstep_more':  (S, 'movement', 'steps on metal (clang), snow (crunch), sand (hiss), water (slosh), carpet (thud)', (), r'metal step|snow|sand|puddle'),
 'jump':           (S, 'movement', 'short rising blip with a soft whoosh', ('jump',), r'jumps?'),
 'land':           (S, 'movement', 'low soft thump on landing', ('land',), r'land(ing)?\b'),
 'double_jump':    (S, 'movement', 'second, higher jump blip with a small flutter', (), r'double.?jump|flap'),
 'dash':           (S, 'movement', 'fast air whoosh', ('dash',), r'dash|dodge|roll'),
 'slide':          (S, 'movement', 'scraping slide noise, 0.4 s', (), r'slide|sliding'),
 'climb':          (S, 'movement', 'hand-grab tap on a ladder rung or ledge', ('climb',), r'climb|ladder|ledge'),
 'swim':           (S, 'movement', 'water stroke splash and bubbles', ('swim_splash',), r'swim|stroke'),
 'underwater':     (S, 'movement', 'muffled bubble burble while under water, short gasp-like tone on surfacing', (), r'underwater|bubbles?|dive|diving'),
 'grapple':        (S, 'movement', 'rope fire zip, then a metal clack when it catches', (), r'grappl|hook|rope'),
 'glide':          (S, 'movement', 'steady soft wind rush loop while gliding or flying', (), r'glid|wind rush|wings?'),
 'jetpack':        (S, 'movement', 'rough hissing thrust loop with a start and a stop', (), r'jetpack|thrust'),
 'ground_pound':   (S, 'movement', 'falling whistle then a heavy thud', (), r'pound|stomp'),
 'board_roll':     (S, 'movement', 'rolling wheels or ski carve loop, grind scrape, trick land clack', (), r'skate|grind|ski\b|carve|snowboard'),
 'zip_swing':      (S, 'movement', 'cable zip loop or a vine creak and whoosh on a swing', (), r'zip.?line|swing on|vine'),
 'teleport':       (S, 'movement', 'shimmering up-down sweep', (), r'teleport|warp'),
 'bounce':         (S, 'movement', 'springy boing', (), r'bounce|spring|boing|trampoline'),
 'fall_respawn':   (S, 'movement', 'falling whistle and a soft pop on respawn', (), r'fall(s|ing)? (off|out)|respawn'),
 'bump':           (S, 'movement', 'dull thud into a wall', ('bump',), r'bump'),
 'stamina_out':    (S, 'movement', 'tired low puff when stamina runs out', (), r'stamina|out of breath'),
 # melee and hits
 'swing':          (S, 'combat', 'air swish of a weapon or fist', ('swing',), r'swing|swish|slash|punch'),
 'hit_light':      (S, 'combat', 'short light smack', ('hit_light',), r'hit|impact|punch'),
 'hit_heavy':      (S, 'combat', 'heavy crunching thump', ('hit_heavy',), r'heavy hit|smash|crunch'),
 'block':          (S, 'combat', 'dull shield knock', ('block',), r'block|shield'),
 'parry':          (S, 'combat', 'bright metal ring with a tiny freeze', (), r'parry|deflect|clash|clang'),
 'critical':       (S, 'combat', 'sharp extra crack on a critical hit', (), r'critical|crit\b'),
 'combo':          (S, 'combat', 'rising pitched tick per combo step', (), r'combo'),
 'charge':         (S, 'combat', 'rising hum while charging, release burst', (), r'charge'),
 'hurt':           (S, 'combat', 'player hurt: short low buzz-thump (non-vocal)', ('hurt',), r'hurt|damage|pain'),
 'player_death':   (S, 'combat', 'player defeated: falling tone and a thud', (), r'death|die|dies|ko\b|knock.?out'),
 'status_tick':    (S, 'combat', 'poison bubble, burn crackle, freeze crystal tick per status hit', (), r'poison|burn|freeze|stun|status'),
 'heal':           (S, 'combat', 'soft rising sparkle when healed', ('pickup_heart',), r'heal|potion|regen'),
 'armour_hit':     (S, 'combat', 'metallic clink when armour or an energy shield soaks a hit; shield-break shatter', (), r'armou?r|shield (pop|break)'),
 'revive':         (S, 'combat', 'warm rising chord when a downed ally gets up', (), r'reviv|downed'),
 'takedown':       (S, 'combat', 'quiet muffled grab and thump', (), r'takedown|silent kill'),
 'throw':          (S, 'combat', 'throw whoosh, then a thunk where it lands', ('swing',), r'throw|toss|grenade'),
 # weapons
 'gunshot':        (S, 'weapons', 'short dry crack with a noise tail, a few calibres (pistol, rifle, shotgun)', ('shoot',), r'gun|shot|shots|fire|rifle|pistol|shotgun'),
 'reload':         (S, 'weapons', 'two metal clicks and a slide', (), r'reload|magazine|clip'),
 'empty_click':    (S, 'weapons', 'dry tiny click when out of ammo', (), r'empty|dry fire|out of ammo'),
 'shell':          (S, 'weapons', 'small bright tinkle of a falling shell', (), r'shell|casing|brass'),
 'weapon_switch':  (S, 'weapons', 'quick cloth and metal rattle', (), r'weapon switch|swap|holster|draw'),
 'projectile_hit': (S, 'weapons', 'bullet or arrow hits a wall or target', ('projectile_hit',), r'ricochet|projectile|arrow'),
 'explosion':      (S, 'weapons', 'big noise burst with a low rumble tail', ('explosion',), r'explo|bomb|boom|blast'),
 'rocket':         (S, 'weapons', 'rocket launch whoosh with a hiss trail', (), r'rocket|missile|launcher'),
 'laser':          (S, 'weapons', 'buzzing zap or beam hum', (), r'laser|beam|zap|plasma|blaster'),
 'auto_fire':      (S, 'weapons', 'machine-gun loop of rapid cracks with a clean stop', ('shoot',), r'auto.?fire|machine.?gun|minigun|rapid'),
 'overheat':       (S, 'weapons', 'steam hiss and a locked buzz when a weapon overheats', (), r'overheat|vent'),
 'bow':            (S, 'weapons', 'string stretch creak and a twang', ('shoot',), r'\bbow\b|string|twang|slingshot'),
 'artillery':      (S, 'weapons', 'distant thump and a falling whistle', ('explosion',), r'artillery|mortar|shell(ing)? whistle|cannon'),
 'boomerang':      (S, 'weapons', 'whirring loop that comes and goes', (), r'boomerang|whirr'),
 # magic
 'magic_cast':     (S, 'magic', 'shimmering bell sweep', ('magic_cast',), r'magic|spell|cast|ability|abilities'),
 'magic_impact':   (S, 'magic', 'sparkle burst where a spell lands', ('projectile_hit',), r'spell hit|magic hit|sparkle'),
 'summon':         (S, 'magic', 'low swell and a pop as something appears', (), r'summon|conjur'),
 'transform':      (S, 'magic', 'warbling rising sweep for a transformation, evolve or grow and shrink', ('powerup',), r'transform|evolv|grow|shrink|morph'),
 'time_fx':        (S, 'magic', 'slowed reverse whoosh for bullet time, rewind or time stop', (), r'rewind|slow.?mo|bullet.?time|time stop'),
 # UI
 'ui_move':        (S, 'UI', 'tiny cursor tick', ('ui_move',), r'cursor|menu'),
 'ui_select':      (S, 'UI', 'bright two-note confirm', ('ui_select',), r'confirm|select'),
 'ui_back':        (S, 'UI', 'falling two-note cancel', ('ui_back',), r'cancel|back'),
 'ui_denied':      (S, 'UI', 'low buzz for not allowed', ('ui_denied',), r'denied|error|buzz'),
 'pause':          (S, 'UI', 'soft pause chime', ('pause',), r'pause'),
 'text_blip':      (S, 'UI', 'per-letter dialogue blip, a few pitches for different speakers', (), r'blip|text sound|typing|letter'),
 'notify':         (S, 'UI', 'quest, mission or objective update chime', (), r'notif|objective|mission|quest'),
 'achievement':    (S, 'UI', 'short bright unlock sparkle', ('secret_found',), r'achievement|unlock|trophy'),
 'buy':            (S, 'UI', 'coin-drop register ching for buying or selling', ('pickup_coin',), r'buy|sell|shop|purchase|cash'),
 'countdown':      (S, 'UI', 'three beeps and a higher go beep', (), r'countdown|beep|3.?2.?1'),
 'timer_warn':     (S, 'UI', 'urgent ticking when time runs low, buzzer at zero', (), r'tick|timer|time.?up|buzzer|clock'),
 'score_tick':     (S, 'UI', 'fast counting ticks for a score tally', (), r'tally|score|points'),
 'menu_open':      (S, 'UI', 'paper or panel swish when the map, inventory or menu opens', (), r'inventory|map open|panel'),
 'craft':          (S, 'UI', 'hammer tap and a done chime when an item is crafted', (), r'craft|forge|anvil|smith'),
 'card':           (S, 'UI', 'card draw flick, card play slap, shuffle riffle', (), r'card|deck|shuffle'),
 'dice':           (S, 'UI', 'dice rattle and roll clatter', (), r'dice|die roll'),
 'slot_spin':      (S, 'UI', 'reel spin clicks and a win ding', (), r'slot|gacha|reel|roulette'),
 'ping':           (S, 'UI', 'map ping blip', (), r'ping|marker'),
 'radar':          (S, 'UI', 'radar or scanner sweep beep', (), r'radar|scan|sonar|detector'),
 'photo':          (S, 'UI', 'camera shutter click', (), r'shutter|photo|camera click'),
 # pickups
 'pickup_coin':    (S, 'pickups', 'short bright coin blip', ('pickup_coin',), r'coins?|money|ring'),
 'pickup_gem':     (S, 'pickups', 'sparkly two-tone gem chime', ('pickup_gem',), r'gems?|crystal|jewel|berry|star'),
 'pickup_key':     (S, 'pickups', 'small metal key jingle', ('pickup_key',), r'\bkeys?\b'),
 'pickup_heart':   (S, 'pickups', 'warm rising health chime', ('pickup_heart',), r'heart|health'),
 'powerup':        (S, 'pickups', 'rising arpeggio for a power-up', ('powerup',), r'power.?up'),
 'pickup_item':    (S, 'pickups', 'soft pop for a generic item, ammo box or loot', (), r'pick.?up|loot|item|ammo'),
 'extra_life':     (S, 'pickups', 'happy jingle for an extra life', (), r'extra life|1.?up|life up'),
 # doors and switches
 'door_open':      (S, 'doors and switches', 'creaky wooden door opening', ('door_open',), r'door'),
 'door_close':     (S, 'doors and switches', 'door shutting thud', (), r'door clos|slam'),
 'door_locked':    (S, 'doors and switches', 'rattle of a locked door', ('door_locked',), r'locked'),
 'door_metal':     (S, 'doors and switches', 'sliding metal or sci-fi door hiss', (), r'airlock|hatch|sliding door|gate'),
 'lever':          (S, 'doors and switches', 'lever or switch clunk', ('lever',), r'lever|switch'),
 'button':         (S, 'doors and switches', 'small button or pressure plate click', ('lever',), r'button|plate'),
 'chest_open':     (S, 'doors and switches', 'chest lid creak and a sparkle', ('chest_open',), r'chest|crate|loot box'),
 'portal':         (S, 'doors and switches', 'humming swirl loop and a whoosh on entry', (), r'portal|gateway'),
 'lockpick':       (S, 'doors and switches', 'tiny pin clicks and a clunk when it opens; keypad beeps', (), r'lockpick|keypad|code lock|hack'),
 'push_block':     (S, 'doors and switches', 'stone scrape while pushing', (), r'push|scrape|drag'),
 'break':          (S, 'doors and switches', 'wood or crate smash, glass shatter, brick crumble', (), r'break|smash|shatter|crumble|destroy'),
 'machine_move':   (S, 'doors and switches', 'moving platform or elevator hum and clank', (), r'elevator|lift|platform|gear'),
 'trap':           (S, 'doors and switches', 'trap spring snap, spike clang, saw whirr', (), r'trap|spike|saw'),
 # creatures
 'enemy_alert':    (S, 'creatures', 'sharp alert stab when an enemy notices you', ('enemy_alert',), r'alert|spotted|notice'),
 'enemy_die':      (S, 'creatures', 'enemy defeated: pop and falling tone', ('enemy_die',), r'enemy (die|death)|defeat|kill'),
 'boss_roar':      (S, 'creatures', 'low synthetic roar (non-vocal)', ('boss_roar',), r'roar|boss'),
 'monster_idle':   (S, 'creatures', 'low growl, chitter or gurgle for monsters nearby, a few voices', (), r'growl|monster|creature|zombie|grunt'),
 'creature_attack':(S, 'creatures', 'snap, bite or screech as a creature attacks', (), r'bite|snap|screech|attack sound'),
 'animal':         (S, 'creatures', 'synth animal calls: moo, cluck, bark, neigh, bird chirp', (), r'animal|cow|chicken|dog|horse|bird|moo|bark'),
 'pet_happy':      (S, 'creatures', 'happy chirp or purr when a pet or companion is pleased', (), r'pet\b|purr|happy|cute'),
 'stalker':        (S, 'creatures', 'heartbeat and a rising hiss when the hunter is close', (), r'heartbeat|stalk|chase'),
 # vehicles
 'engine':         (S, 'vehicles', 'engine loop that pitches with speed, idle and rev', (), r'engines?|motor|rev'),
 'skid':           (S, 'vehicles', 'tyre screech on a drift or hard brake', (), r'skid|drift|tyre|tire|screech'),
 'boost':          (S, 'vehicles', 'boost whoosh and roar', (), r'boost|nitro|turbo'),
 'crash':          (S, 'vehicles', 'metal crunch and scrape on a crash', (), r'crash|collision|wreck'),
 'horn':           (S, 'vehicles', 'car horn honk; siren loop for police', (), r'horn|honk|siren'),
 'aircraft':       (S, 'vehicles', 'propeller or jet loop; helicopter rotor chop', (), r'plane|jet|propeller|helicopter|rotor'),
 'boat':           (S, 'vehicles', 'outboard motor and bow splashes', (), r'boat|ship|sail'),
 'mech':           (S, 'vehicles', 'heavy servo stomp and whine', (), r'mech\b|servo|robot'),
 'spaceship':      (S, 'vehicles', 'ship thrust hum and a hyperspace swoosh', (), r'spaceship|hyperspace|starship|thruster'),
 'vehicle_enter':  (S, 'vehicles', 'door click and engine start', (), r'enter (the )?(car|vehicle)|ignition'),
 'kart_item':      (S, 'vehicles', 'item box roll and a fire whoosh for race items', (), r'item box|kart'),
 # environment and work
 'water':          (S, 'environment', 'splash, drip and flowing water', ('swim_splash',), r'water|splash|river|wave'),
 'fire':           (S, 'environment', 'crackling fire loop and a torch whoosh', (), r'fire|torch|flame|campfire'),
 'weather':        (S, 'environment', 'rain loop, thunder clap, wind gust', (), r'rain|thunder|storm|weather|wind'),
 'mine':           (S, 'environment', 'pick on stone and wood chop', ('footstep_stone', 'footstep_wood'), r'mine|mining|chop|pickaxe|axe'),
 'place_block':    (S, 'environment', 'block or piece placed thock, building snap', ('land',), r'place|building|snap|build'),
 'dig':            (S, 'environment', 'shovel dig and soil thud', ('footstep_grass',), r'dig|shovel|till|plant|farm'),
 'cook':           (S, 'environment', 'sizzle loop and a done ding', (), r'cook|sizzle|fry|oven'),
 'fish':           (S, 'environment', 'line cast whip, plop, reel clicks, bite tug', (), r'fish|reel|cast'),
 'machine':        (S, 'environment', 'factory or conveyor hum loop, clanks', (), r'machine|conveyor|factory|belt'),
 'alarm':          (S, 'environment', 'alarm wail or warning klaxon', (), r'alarm|klaxon|warning'),
 'crowd':          (S, 'environment', 'synth crowd cheer and boo', (), r'crowd|cheer|audience|applause|boo'),
 'ball':           (S, 'environment', 'ball kick, bounce, net swish, whistle', (), r'ball|kick|whistle|net'),
 'pinball':        (S, 'environment', 'flipper clack, bumper ding, ball roll', (), r'flipper|bumper|pinball'),
 'instrument':     (S, 'environment', 'playable instrument notes: a few pitched tones', (), r'instrument|ocarina|flute|guitar|piano|drum'),
 # feedback
 'level_clear':    (S, 'feedback', 'cheerful short fanfare at the end of a level', ('level_clear', 'goal_reached'), r'win|victory|clear|complete|fanfare'),
 'game_over':      (S, 'feedback', 'falling sad sting', ('game_over',), r'game over|lose|defeat|fail'),
 'game_start':     (S, 'feedback', 'bright start sting', ('game_start', 'new_game_loaded'), r'start|title'),
 'checkpoint':     (S, 'feedback', 'soft chime when progress is saved', ('checkpoint',), r'checkpoint|save'),
 'goal':           (S, 'feedback', 'goal or lap-finish ding', ('goal_reached',), r'goal|finish|lap'),
 'secret':         (S, 'feedback', 'mysterious rising sparkle', ('secret_found',), r'secret|hidden|discover'),
 'level_up':       (S, 'feedback', 'rising arpeggio when the player levels up', ('powerup',), r'level.?up|xp|experience'),
 'round':          (S, 'feedback', 'round start bell and round end gong; announcer call as text plus a sting', (), r'round|bell|announcer|fight'),
 'low_health':     (S, 'feedback', 'slow warning beep when health is low', (), r'low health|warning beep'),
 'wanted':         (S, 'feedback', 'tense siren sting when the wanted level rises; jail door clank', (), r'wanted|police|jail|arrest'),
 'jump_scare':     (S, 'feedback', 'loud harsh stab for a scare', (), r'scare|scream|stab'),
 'rhythm_hit':     (S, 'feedback', 'note hit tick, perfect sparkle, miss thud', (), r'rhythm|note hit|beat'),
 # music
 'music_menu':     (M, 'music', 'slow calm title loop', ('music_title',), r'title (music|theme)|menu music'),
 'music_explore':  (M, 'music', 'calm walking loop while exploring', ('music_walk',), r'music|soundtrack|songs?'),
 'music_battle':   (M, 'music', 'faster tense battle loop', (), r'battle|combat|fight|action|chase'),
 'music_boss':     (M, 'music', 'heavy driving boss loop', (), r'boss'),
 'music_town':     (M, 'music', 'warm cheerful town or shop loop', (), r'town|shop|village|hub|cafe'),
 'music_dungeon':  (M, 'music', 'low dark dungeon or cave loop', (), r'dungeon|cave|crypt|underground'),
 'music_race':     (M, 'music', 'fast upbeat race loop', (), r'race|racing|driving|radio'),
 'music_horror':   (M, 'music', 'low droning tension bed', (), r'horror|tension|dread|creepy|scary'),
 'music_stealth':  (M, 'music', 'quiet pulsing stealth loop that rises when spotted', (), r'stealth|sneak|alert music'),
 'music_puzzle':   (M, 'music', 'light thinking loop', (), r'puzzle|thinking'),
 'music_rhythm':   (M, 'music', 'full songs with a steady tempo map for rhythm play', (), r'rhythm|song select|beat.?(map|sync)|songs'),
 'music_story':    (M, 'music', 'slow sad or tender story cue for cutscenes', (), r'cutscenes?|sad|ending|credits|mood'),
 'music_overworld':(M, 'music', 'bright travelling loop for a world map or open world', (), r'overworld|world map|open world|travel'),
 'music_layers':   (M, 'music', 'adaptive layers that come in with danger or speed', (), r'layers?|stems?|adaptive|dynamic music'),
 'victory_jingle': (M, 'music', 'short win jingle', ('level_clear',), r'victory|win jingle|jingle|fanfare'),
 'game_over_music':(M, 'music', 'short game over sting', ('game_over',), r'game over'),
 # ambience
 'amb_field':      (M, 'ambience', 'outdoor field with birds and wind', ('ambience_garden',), r'ambien\w*|field|garden|meadow|outdoor'),
 'amb_room':       (M, 'ambience', 'quiet indoor room tone', ('ambience_room',), r'indoor|room tone|house|interior'),
 'amb_dungeon':    (M, 'ambience', 'cave drips and low air', ('ambience_dungeon',), r'dungeon|cave|crypt'),
 'amb_city':       (M, 'ambience', 'distant traffic and city hum', (), r'city|traffic|street|urban'),
 'amb_forest_night':(M,'ambience', 'insects, owls and a night breeze', (), r'night|forest|insects|jungle'),
 'amb_water':      (M, 'ambience', 'waves, a river or a beach', (), r'sea|ocean|beach|river|shore|tide'),
 'amb_wind_snow':  (M, 'ambience', 'cold wind for snow, mountains and desert', (), r'snow|mountain|desert|wind|ice'),
 'amb_space':      (M, 'ambience', 'ship hum and space drone', (), r'space|station|ship hum|sci.?fi'),
 'amb_factory':    (M, 'ambience', 'machine hall drone', (), r'factory|machine|industrial'),
 'amb_crowd':      (M, 'ambience', 'stadium or arena crowd bed', (), r'stadium|arena|crowd'),
 'amb_storm':      (M, 'ambience', 'rain and thunder loop', (), r'rain|storm|thunder'),
 'amb_underwater': (M, 'ambience', 'muffled underwater drone', (), r'underwater|deep sea'),
 'amb_horror':     (M, 'ambience', 'dark drone and odd creaks', (), r'horror|creak|haunt|dread'),
}

# mechanic id regex -> sound events it needs (all matching rules add up; ids with no rule make no noise of their own)
MECH = [
 (r'^walking$|^footsteps$|^sprint$|^crouch$|^parkour$|^auto-run$|^grid-step$|^click-to-move$', ['footstep']),
 (r'^footsteps$|^biomes$|^interiors$', ['footstep_more']),
 (r'^jumping$|^variable-jump$|^coyote-time$|^wall-jump$', ['jump', 'land']),
 (r'^double-jump$|^flapping$', ['double_jump']), (r'^dash$|^dodge-roll$', ['dash']), (r'^slide$', ['slide']),
 (r'^climbing$|^ledge-grab$', ['climb']), (r'^swimming$|^diving$|^underwater$', ['swim', 'underwater']),
 (r'^grappling-hook$', ['grapple']), (r'^gliding$|^flying$|^flight-only$', ['glide']), (r'^jetpack$', ['jetpack']),
 (r'^ground-pound$|^stomp-enemies$', ['ground_pound']), (r'^skateboarding$|^skiing$|^board-tricks$|^tricks$', ['board_roll']),
 (r'^zip-lines$|^swinging$', ['zip_swing']), (r'^teleport$|^portals$|^hyperspace-jump$', ['teleport']),
 (r'^bounce-pads$|^launch-physics$', ['bounce']), (r'^fall-respawn$|^instant-retry$', ['fall_respawn']), (r'^stamina$', ['stamina_out']),
 (r'^ball-rolling$', ['ball']), (r'^mounts$', ['animal', 'footstep']), (r'^wall-run$', ['footstep', 'dash']),
 (r'^zero-gravity$|^low-gravity$', ['glide']),
 (r'^melee-attack$|^walking-sim-combat$|^combos$|^bot-combat$', ['swing', 'hit_light', 'hit_heavy']), (r'^combos$', ['combo']),
 (r'^blocking$', ['block']), (r'^parry$', ['parry']), (r'^critical-hits$|^double-damage-powerup$', ['critical']),
 (r'^hold-to-charge$|^charge-tackle$|^special-moves$|^aim-power-shot$', ['charge']),
 (r'^hit-points$|^percent-damage$|^one-hit-death$|^hit-feedback$|^knockback$|^directional-influence-knock$', ['hurt', 'player_death']),
 (r'^hit-feedback$|^knockback$', ['hit_heavy']), (r'^status-effects$|^damage-types', ['status_tick']),
 (r'^health-regen$|^healing-items$', ['heal']), (r'^armour$|^energy-shield$', ['armour_hit']), (r'^downed-revive$', ['revive']),
 (r'^stealth-takedown$', ['takedown']), (r'^throwing$|^explosives$', ['throw']),
 (r'^shooting$|^aiming$|^aim-down-sights$|^twin-stick-aim$|^dual-wield$|^auto-aim$|^jamming$', ['gunshot', 'projectile_hit']),
 (r'^ammo$|^ammo-counter$', ['reload', 'empty_click', 'pickup_item']), (r'^shooting$|^auto-fire$', ['shell']),
 (r'^weapon-switching$|^dual-wield$', ['weapon_switch']), (r'^explosives$|^destructible-props$|^vehicle-damage$', ['explosion']),
 (r'^auto-fire$|^bullet-patterns$|^killstreaks$', ['auto_fire']), (r'^overheat-lockout$', ['overheat']),
 (r'^projectiles$', ['bow', 'projectile_hit']), (r'^slingshot-pull-release$', ['bow']), (r'^artillery-aim$', ['artillery']),
 (r'^boomerang$', ['boomerang']), (r'^killstreaks$', ['rocket', 'notify']), (r'^vehicle-combat$|^mechs$', ['rocket', 'gunshot']),
 (r'^magic-spells$|^special-abilities$|^enchanting-brewing$', ['magic_cast', 'magic_impact']), (r'^summons$', ['summon']),
 (r'^transform-evolve$|^grow-shrink$|^power-up-suits$', ['transform']), (r'^bullet-time$|^time-rewind$|^time-loop$|^real-time-pause$', ['time_fx']),
 (r'^title-menu$|^pause-menu$|^settings-menu$|^level-select$|^save-slots$|^character-select$|^character-customiser$|^accessibility-toggles$|^bot-menus$|^difficulty$', ['ui_move', 'ui_select', 'ui_back']),
 (r'^title-menu$', ['music_menu', 'game_start']), (r'^pause-menu$|^real-time-pause$', ['pause']),
 (r'^dialogue|^subtitles-language$|^tutorial-prompts$|^cutscenes$|^present-evidence$|^detective-evidence$', ['text_blip']),
 (r'^missions$|^quests$|^objective-marker$|^objective-modes$|^escort-rescue$|^delivery$|^cargo-delivery$', ['notify']),
 (r'^achievements$|^unlockables$|^meta-progression$|^prestige$|^high-score-stats$|^leaderboards$', ['achievement']),
 (r'^shops$|^trading$|^economy$|^market-prices$|^loans$|^bribery$|^order-serving$|^budget-ledger$|^upgrades$|^reroll-offers$', ['buy', 'ui_denied']),
 (r'^time-limit$|^match-clock$|^race-ai$|^racing-laps$|^time-trial$|^quick-time-events$|^shrinking-zone$', ['countdown', 'timer_warn']),
 (r'^score$|^score-counter$|^level-bonus-tally$|^damage-numbers$|^clicker$|^idle-income$|^offline-progress$', ['score_tick']),
 (r'^inventory$|^hotbar$|^equipment$|^map-screen$|^carry-weight$|^starting-loadout$|^wearable-cosmetics$', ['menu_open', 'ui_move']),
 (r'^crafting|^smelting$|^combine-items$|^vehicle-building$|^tool-tiers$|^durability$', ['craft']),
 (r'^deck-building$|^card-hand$|^card-draft$|^effect-interpreter$', ['card']), (r'^dice$|^board-movement', ['dice']),
 (r'^slot-machine-gacha$|^loot-rarity$', ['slot_spin']), (r'^ping-markers$|^waypoint$', ['ping']),
 (r'^radar$|^minimap$|^scanner-pulse$|^security-cameras$|^ghost-hunting$', ['radar']), (r'^photo-mode$|^photography$', ['photo']),
 (r'^pickups$|^collectibles$|^coins|^bonus-stage-room$', ['pickup_coin', 'pickup_gem']), (r'^keys-and-doors$', ['pickup_key', 'door_open', 'door_close', 'door_locked']),
 (r'^power-ups$|^double-damage-powerup$|^run-upgrades$|^item-synergies$', ['powerup']), (r'^loot-drops$|^interact-use$|^inspect-items$|^use-item-on$', ['pickup_item']),
 (r'^lives$', ['extra_life', 'player_death']),
 (r'^interiors$|^housing$|^room-graph$|^move-in-out$', ['door_open', 'door_close']), (r'^goal-gates$|^hacking-terminal$|^code-lock-panel$', ['door_metal']),
 (r'^switches$|^pressure-plates', ['lever', 'button']), (r'^loot-containers$|^treasure-maps$', ['chest_open']), (r'^portals$', ['portal']),
 (r'^lockpicking$|^lockpick-pins$|^code-locks$|^code-lock-panel$|^hacking', ['lockpick']),
 (r'^pushing-blocks$|^physics-objects$|^tilt-board-maze$', ['push_block']), (r'^breakable-blocks$|^destructible-props$|^cleaning$', ['break']),
 (r'^moving-platforms$|^falling-platforms$|^on-rails$|^conveyors$', ['machine_move']), (r'^hazards$|^cage-trap$|^darkness-hazard$', ['trap', 'hurt']),
 (r'^enemy-ai$|^patrol-ai$|^vision-cones$|^noise-detection$|^stealth$|^disguises$|^creature-pathfinding$|^enemy-waves$|^elite-variants$|^taunt-aggro$', ['enemy_alert']),
 (r'^enemy-ai$|^enemy-waves$|^night-monsters$|^base-defence$|^bosses$|^faction-infighting$|^practice-dummies$', ['enemy_die', 'monster_idle', 'creature_attack']),
 (r'^bosses$|^boss-phases$', ['boss_roar', 'music_boss']), (r'^ambient-wildlife$|^farm-animals$|^taming$|^breeding-family$|^mounts$', ['animal']),
 (r'^pets$|^virtual-pet|^companions$|^monster-collecting$|^relationships$|^gifts$', ['pet_happy']),
 (r'^stalker$|^chase-sequences$|^hiding$|^sanity$', ['stalker', 'music_horror']), (r'^jump-scares$', ['jump_scare']),
 (r'^driving$|^enter-vehicle$|^car-stealing$|^motorbikes$|^racing-laps$|^vehicle-only$|^race-ai$|^arcade-handling$|^sim-handling$|^traffic$|^bot-driving$|^vehicle-tuning$|^hover-craft-ride$', ['engine']),
 (r'^drifting$|^driving$|^surface-grip$|^arcade-handling$', ['skid']), (r'^boost$|^slipstream$', ['boost']),
 (r'^vehicle-damage$|^vehicle-ram$|^driving$|^traffic$', ['crash']), (r'^traffic$|^wanted-level$|^road-network$', ['horn']),
 (r'^planes$|^helicopters$|^flight-only$', ['aircraft']), (r'^boats$', ['boat', 'water']), (r'^mechs$', ['mech']),
 (r'^spaceflight$|^hyperspace-jump$|^docking$', ['spaceship']), (r'^enter-vehicle$|^car-stealing$', ['vehicle_enter']), (r'^kart-items$', ['kart_item']),
 (r'^weather$', ['weather', 'amb_storm']), (r'^torches-light$|^torch-battery$|^cooking$|^body-temperature$|^temperature$', ['fire']),
 (r'^mining$|^voxel-world$|^tool-tiers$', ['mine']), (r'^block-placing$|^building$|^base-building$|^grid-build$|^snap-pieces$|^level-pieces$|^tower-placement$|^decorating$|^city-zoning$', ['place_block']),
 (r'^farming$', ['dig']), (r'^cooking$', ['cook']), (r'^fishing$', ['fish']),
 (r'^production-chains$|^factory-belts$|^conveyors$|^unit-production$', ['machine', 'amb_factory']),
 (r'^security-cameras$|^wanted-level$|^oxygen$|^base-defence$', ['alarm']), (r'^streamer-reactions$|^team-play$|^pvp-arena$|^tournament-bracket$|^fighting-rounds$', ['crowd']),
 (r'^ball-physics$|^goals-scoring$|^golf-swing$|^ball-sport-team$|^team-play$', ['ball']), (r'^pinball-flippers-bumpers$', ['pinball']),
 (r'^playable-instrument$', ['instrument']), (r'^rhythm-notes$', ['rhythm_hit', 'music_rhythm']),
 (r'^level-clear$|^level-based$|^reach-goal$|^missions$', ['level_clear']), (r'^game-over$|^permadeath$|^lives$', ['game_over', 'game_over_music']),
 (r'^checkpoints$|^save-load$|^save-slots$', ['checkpoint']), (r'^reach-goal$|^goals-scoring$|^racing-laps$|^race-track$|^time-trial$', ['goal']),
 (r'^things-worth-a-look$|^bonus-stage-room$|^cheat-codes$|^treasure-maps$', ['secret']), (r'^xp-levels$|^skill-tree$|^stats$|^level-bonus-tally$', ['level_up']),
 (r'^fighting-rounds$|^ring-out$|^team-match$|^voting-round$|^social-deduction$|^tag-mode$|^pvp-arena$', ['round']),
 (r'^health-bar$|^hit-points$', ['low_health']), (r'^wanted-level$|^arrest-jail$', ['wanted']),
 (r'^music-ambience$|^open-world$|^level-based$|^hub-world$|^endless-world$', ['music_explore', 'amb_field']),
 (r'^enemy-waves$|^arena$|^bot-opponents$|^pvp-arena$|^monster-battles$|^turn-based$|^active-time$|^grid-tactics$', ['music_battle']),
 (r'^shops$|^hub-world$|^npc-crowds$|^npc-schedules$|^life-needs$', ['music_town']), (r'^room-graph$|^procedural-runs$|^maze-generator$', ['music_dungeon', 'amb_dungeon']),
 (r'^racing-laps$|^race-track$|^race-ai$|^time-trial$', ['music_race']), (r'^limited-light$|^jump-scares$|^ghost-hunting$', ['music_horror', 'amb_horror']),
 (r'^stealth$|^vision-cones$|^hiding$', ['music_stealth']), (r'^match-3$|^falling-blocks$|^word-puzzle$|^trivia$|^quiz-questions$|^light-beams|^gravity-flip$|^surface-gels$', ['music_puzzle']),
 (r'^cutscenes$|^dialogue-choices$', ['music_story']), (r'^overworld-map$|^open-world$|^fast-travel$', ['music_overworld']),
 (r'^interiors$|^housing$', ['amb_room']), (r'^npc-crowds$|^road-network$|^traffic$', ['amb_city']), (r'^day-night$|^night-monsters$|^seasons$', ['amb_forest_night']),
 (r'^swimming$|^boats$|^fishing$', ['amb_water']), (r'^biomes$|^temperature$|^body-temperature$', ['amb_wind_snow']),
 (r'^spaceflight$|^zero-gravity$|^docking$', ['amb_space']), (r'^underwater$|^diving$|^oxygen$', ['amb_underwater']),
 (r'^team-play$|^ball-sport-team$|^fighting-rounds$', ['amb_crowd']), (r'^streamer-reactions$|^takeover$', ['ui_select']),
 (r'^emotes-gestures$', ['pet_happy']), (r'^dice$|^board-movement-dice$', ['dice']), (r'^random-events$|^calendar-events$', ['notify']),
 (r'^bot-stuck-recovery$', ['bump']), (r'^creature-animation$', ['monster_idle']),
]
SOUND_LINE = re.compile(r'\b(sounds?|music|sfx|audio|soundtrack|jingles?|songs?|ambien\w*|announcer|voice lines?|beeps?|chimes?|fanfares?|stingers?)\b', re.I)
SFX_WORD = re.compile(r'\b(sounds?|sfx|audio|beeps?|chimes?|stingers?)\b', re.I)
MUSIC_WORD = re.compile(r'\b(music|soundtrack|songs?|jingles?|fanfares?)\b', re.I)
AMB_WORD = re.compile(r'\bambien\w*\b', re.I)
NEG = re.compile(r'not.allowed|no (original )?(tune|sound|music)|^\s*-?\s*still from memory|not verified', re.I)

def kw(e): return re.compile(r'\b(' + EV[e][4] + r')', re.I)
KW = {e: kw(e) for e in EV}

def line_events(line):
    """Keyword sort of one sound line into events: sfx events only if the line says sound/sfx, music only if music, etc."""
    out, low = set(), line.lower()
    for e, (t, kind, *_r) in EV.items():
        if e == 'music_explore' or kind == 'ambience' and e == 'amb_field': continue
        if kind == 'ambience' and not AMB_WORD.search(low): continue
        if kind == 'music' and not MUSIC_WORD.search(low): continue
        if t == S and not SFX_WORD.search(low): continue
        if KW[e].search(line): out.add(e)
    if MUSIC_WORD.search(low) and not any(EV[e][1] == 'music' for e in out): out.add('music_explore')
    if AMB_WORD.search(low) and not any(EV[e][1] == 'ambience' for e in out): out.add('amb_field')
    return out

def snip(l):
    """Long lines: only the text within 90 characters of a sound word, so a paragraph that mentions sound once adds little."""
    if len(l) <= 200: return l
    return ' ... '.join(l[max(0, m.start() - 90):m.end() + 90] for m in SOUND_LINE.finditer(l))

def sections(path):
    sec, out = 0, []
    for l in open(path, encoding='utf-8'):
        m = re.match(r'##\s+(\d+)\.', l)
        if m: sec = int(m.group(1))
        out.append((sec, l.rstrip('\n')))
    return out

# ---------------------------------------------------------------- what the engine plays today
def engine_plays(ids):
    """ids named in a sfx/play/loop call in engine/core, engine/game, engine/shell, plus record values in library/*.json."""
    used, per_file = set(), {}
    for d in ('engine/core', 'engine/game', 'engine/shell'):
        for f in glob.glob(os.path.join(ROOT, d, '*.cpp')) + glob.glob(os.path.join(ROOT, d, '*.h')):
            if f.endswith('_checks.cpp'): continue
            got = set()
            for l in open(f, encoding='utf-8', errors='replace'):
                if re.search(r'sfx\s*(\(|->play)|\.play\(|\.loop\(', l):
                    got |= set(re.findall(r'"([a-z_0-9]+)"', l))
            per_file[os.path.basename(f)] = got
            used |= got
    for f in glob.glob(os.path.join(ROOT, 'library', '**', '*.json'), recursive=True):
        if os.sep + 'titles' + os.sep in f: continue  # our own output (sounds_needed.json) must not count as a record
        try: t = open(f, encoding='utf-8').read()
        except OSError: continue
        used |= set(re.findall(r'"(?:sfx|footstep|music|ambience|sound)":\s*"([a-z_0-9]+)"', t))
    return used & ids, used - ids, per_file

def ref_counts():
    """How many clips in the owner's reference set have a title matching each event (counts only)."""
    try: rows = json.load(open(REF_CATALOG, encoding='utf-8'))['sounds']
    except (OSError, ValueError, KeyError): return None
    titles = [re.sub(r'[_\-]+', ' ', r.get('title', '')) for r in rows]
    return {e: sum(1 for t in titles if KW[e].search(t)) for e in EV}

def main():
    sounds = json.loads(rd('assets/sounds/sounds.json'))
    ids = set(sounds)
    for e, v in EV.items():
        assert v[0] in (S, M) and all(c in ids for c in v[3]), e
    mechs = json.loads(rd('library/mechanics.json'))['mechanics']
    need = {x['id']: x['slugs'] for x in json.loads(rd('library/titles/mechanics_needed.json'))}
    m_events = {}
    for m in mechs:
        ev = []
        for rx, es in MECH:
            if re.search(rx, m['id']): ev += [e for e in es if e not in ev]
        assert all(e in EV for e in ev), (m['id'], ev)
        m_events[m['id']] = ev
    used, missing_ids, per_file = engine_plays(ids)

    files = sorted(glob.glob(os.path.join(ROOT, 'library/titles/games/*.md')))
    per_game = {}  # slug -> event -> sources
    for f in files:
        slug = os.path.splitext(os.path.basename(f))[0]
        g = per_game.setdefault(slug, {})
        for sec, l in sections(f):
            if sec not in (2, 3, 7, 8, 9) or not SOUND_LINE.search(l) or NEG.search(l): continue
            for e in line_events(snip(l)):
                g.setdefault(e, []).append('s%d: %s' % (sec, re.sub(r'\s+', ' ', l.strip(' -|*'))[:140]))
    for mid, slugs in need.items():
        for slug in slugs:
            if slug in per_game:
                for e in m_events.get(mid, []): per_game[slug].setdefault(e, []).append('mechanic: ' + mid)

    games_of = {e: sorted(s for s, g in per_game.items() if e in g) for e in EV}
    refs = ref_counts()
    cov = lambda e: ', '.join('`%s`' % c for c in EV[e][3]) or 'to be made'
    plays = lambda e: any(c in used for c in EV[e][3])

    # ---- json
    out_json = {s: [{'kind': EV[e][1], 'sound': e, 'source': src[:6], 'covered_by': list(EV[e][3]), 'to_be_made': not EV[e][3]}
                    for e, src in sorted(g.items())] for s, g in sorted(per_game.items())}
    open(os.path.join(ROOT, 'library/titles/sounds_needed.json'), 'w', encoding='utf-8', newline='\n').write(json.dumps(out_json, indent=1) + '\n')

    # ---- markdown
    n_req = sum(len(g) for g in per_game.values())
    n_cov = sum(1 for g in per_game.values() for e in g if EV[e][3])
    unused = sorted(ids - used)
    unused_files = sum(len(sounds[i]['files']) for i in unused)
    helped = sorted(e for e in EV if any(c in unused for c in EV[e][3]) and games_of[e])
    o = ['# Sound order: what sounds the games need', '',
         'Made by `tools/sound_order.py` (rerun it after breakdowns or sounds change) from `library/titles/games/*.md`',
         '(%d games). A game asks for a sound when (a) one of its lines that talks about sound, music or' % len(files),
         'ambience names it (keyword sort; "not allowed" and "not verified" lines skipped), or (b) it needs a mechanic',
         '(`mechanics_needed.json`) whose rule below makes that noise. Each sound counts once per game. "Covered by" names files in',
         '`assets/sounds/` (by id; `<id>_<n>.wav`) that already fit; "engine plays" says whether any engine code or record plays that id.', '',
         '**Counts are approximate**: the keyword sort misfiles some lines, mechanic rules are guesses about what makes a noise, and',
         'rows overlap. Treat the order as a guide, not an exact tally. All sounds are our own synthesised sounds (`tools/make_sounds.py`),',
         'described by what they do; none copies or imitates any game\'s sound, jingle, theme or voice.', '',
         'Self-check: %d breakdowns read, %d sound requests (game x sound), %d covered by an existing file, %d to be made.' % (len(files), n_req, n_cov, n_req - n_cov), '']
    if refs is not None:
        o += ['"Ref clips": how many clips in the owner\'s style reference set (`$ORE_REFS\\sounds`, catalogue',
              '`$SOUND_LIBRARY\\catalog.json`; named as the style source in `.claude/skills/stream-everything-ps1/motion-sound-voice.md`)',
              'have a title with the same keyword. It hints where his taste has examples to measure (length, attack, pitch centre). Measure',
              'only: never copy, sample, pitch-shift or trace them.', '']
    def table(t, kinds_first=True):
        rows = sorted((e for e in EV if EV[e][0] == t and games_of[e]), key=lambda e: (-len(games_of[e]), e))
        h = '| Sound | Kind | Games | What it must sound like | Covered by | Engine plays | ' + ('Ref clips | ' if refs else '') + 'Example games |'
        r = [h, '|' + '---|' * (h.count('|') - 1)]
        for e in rows:
            r.append('| %s | %s | %d | %s | %s | %s | %s%s |' % (e, EV[e][1], len(games_of[e]), EV[e][2], cov(e), 'yes' if plays(e) else 'no',
                     ('%d | ' % refs[e]) if refs else '', ', '.join(games_of[e][:6])))
        return r
    o += ['## Table 1. Sound effects (most games first)', ''] + table(S) + ['']
    o += ['## Table 2. Music and ambience (most games first)', ''] + table(M) + ['']
    o += ['## Table 3. Per mechanic', '',
          'Every mechanic in `library/mechanics.json` that makes a noise of its own, with the sound events it needs. "Games" is from',
          '`mechanics_needed.json`. "Plays today" lists the sound ids called in the engine files its `where` names (empty: nothing found there).', '',
          '| Mechanic | Games | Sound events | Covered | Plays today (in its files) |', '|---|---|---|---|---|']
    for m in sorted(mechs, key=lambda m: (-len(need.get(m['id'], [])), m['id'])):
        ev = m_events[m['id']]
        if not ev: continue
        fl = set(re.findall(r'([a-z_0-9]+\.(?:cpp|h))\b', m.get('where', '')))
        pl = sorted(set().union(*[per_file.get(x, set()) for x in fl]) & ids) if fl else []
        o.append('| %s | %d | %s | %d of %d | %s |' % (m['id'], len(need.get(m['id'], [])), ', '.join(ev), sum(1 for e in ev if EV[e][3]), len(ev), ', '.join(pl)))
    silent = [m['id'] for m in mechs if not m_events[m['id']]]
    o += ['', '%d mechanics have sound events; %d make no noise of their own (camera, bot, layout and data mechanics).' % (len(mechs) - len(silent), len(silent)), '']
    todo = sorted((e for e in EV if not EV[e][3] and games_of[e]), key=lambda e: (-len(games_of[e]), e))[:30]
    o += ['## To be made first (top 30 missing, by games)', '']
    o += ['%d. **%s** (%s, %d games): %s.' % (i + 1, e, EV[e][1], len(games_of[e]), EV[e][2]) for i, e in enumerate(todo)] + ['']
    o += ['## Existing sounds the engine never plays', '',
          '%d of %d ids (%d of the %d files) are named by no engine call or record: %s. They cover these needed sounds: %s.' % (
              len(unused), len(ids), unused_files, sum(len(v['files']) for v in sounds.values()), ', '.join('`%s`' % i for i in unused), ', '.join(helped) or 'none'), '',
          'Engine calls that name an id with no file (silent today): %s.' % (', '.join('`%s`' % i for i in sorted(missing_ids & {'ui', 'pickup', 'ui_click', 'goal'})) or 'none'), '']
    open(os.path.join(ROOT, 'library/titles/SOUND_ORDER.md'), 'w', encoding='utf-8', newline='\n').write('\n'.join(o) + '\n')
    print('self-check: %d breakdowns read, %d sound requests, %d covered, %d to be made' % (len(files), n_req, n_cov, n_req - n_cov))
    print('unused ids:', len(unused), 'files:', unused_files, 'cover:', helped)
    print('top missing:', [(e, len(games_of[e])) for e in todo[:15]])
    assert n_req == sum(len(v) for v in out_json.values()) and len(per_game) == len(files)

if __name__ == '__main__':
    main()
