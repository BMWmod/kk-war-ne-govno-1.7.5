;Elbit PULS "Lahav" of the IDF (2026-12-22). One entry for every version of the launcher (puls_hawk_idf now, others later): the props of the entity hold "puls_idf".
;A shot rocks the truck, blows dust from under it and smoke out of both ends of the tube that fires.
(define "puls_tube"
	name "%0"
	{spawn "startsmoke_big" "shooter%0" x}
	{spawn "startsmoke_big" "tail%0" x}
)
{"puls_idf"
	("hemtt_sound")
	{on fire "gun"
		{ani_play "fire"}
		{spawn "dust_shot_big_2" "basis"}
		{if
			("puls_tube" args 00)
			else ("puls_tube" args 01)
			else ("puls_tube" args 02)
			else ("puls_tube" args 03)
			else ("puls_tube" args 04)
			else ("puls_tube" args 05)
			else ("puls_tube" args 06)
			else ("puls_tube" args 07)
		}
	}
}
