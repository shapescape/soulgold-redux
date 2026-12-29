OlivineCity_House4_MapScripts::
	.byte 0


OlivineTutorMoveMaster::
# 4 "data/maps/OlivineCity_House4/scripts.pory"
	lock
# 5 "data/maps/OlivineCity_House4/scripts.pory"
	faceplayer
# 6 "data/maps/OlivineCity_House4/scripts.pory"
	goto_if_unset FLAG_TUTOR_MOVES_UNLOCKED, OlivineTutorMoveMaster_2
OlivineTutorMoveMaster_1:
# 10 "data/maps/OlivineCity_House4/scripts.pory"
	msgbox OlivineTutorMoveMaster_Text_0
# 15 "data/maps/OlivineCity_House4/scripts.pory"
	release
	end

OlivineTutorMoveMaster_2:
# 7 "data/maps/OlivineCity_House4/scripts.pory"
	setflag FLAG_TUTOR_MOVES_UNLOCKED
# 8 "data/maps/OlivineCity_House4/scripts.pory"
	special Achievement_CheckAll
	goto OlivineTutorMoveMaster_1


OlivineTutorMoveMaster_Text_0:
# 10 "data/maps/OlivineCity_House4/scripts.pory"
	.string "I'm the Tutor Move Master.\p"
	.string "Tutoring is free. Open a Pokémon's\n"
	.string "summary and press Start on Battle\l"
	.string "Moves to choose Tutor Moves.$"
