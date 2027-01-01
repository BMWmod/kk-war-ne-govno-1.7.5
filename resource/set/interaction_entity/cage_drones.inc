;A raised net shell of the Ukrainian tanks (cage_ukr.inc: Leopard 2A4, 2A6, M1A1SA) catches half of the Lancets and FPV drones that touch the tank (order of the user, 31.12.2026).
;Caught = only a bang, the warhead never appears; every time one field of the net is torn off, so after eight there is nothing left that could catch.
;Nothing changes for tanks without this shell, with the shell lowered (no tag "cage_up") or without a field left: then no dice are thrown and the event runs on as before. Guided missiles, shells, Switchblade, HERO-120, CH-901 do not know the rule.
;The dice fall once per drone, at its first touch of a vehicle ("net_rolled"); "net_caught" is the word to the drone. Both are tags of the drone, no interaction flags.
;No {call ..} before {inherited}: the engine keeps the place of the running event in the event itself and does not put it back after a call, {inherited} would go on in the wrong event.
(define "net_torn"	;the event's entity is the tank here: it loses the field, the drone gets the word, then the two change places back
	{components "shield%0" break}
	{with_effector {tags add "net_caught"} {with_effector}}
)
(define "net_tear"	;the first field of the row that is still there
	{if work "shield%0" ("net_torn" args %0)
	else work "shield%1" ("net_torn" args %1)
	else work "shield%2" ("net_torn" args %2)
	else work "shield%3" ("net_torn" args %3)
	else work "shield%4" ("net_torn" args %4)
	else work "shield%5" ("net_torn" args %5)
	else work "shield%6" ("net_torn" args %6)
	else work "shield%7" ("net_torn" args %7)
	}
)
(define "net_dice"
	{if effector "vehicle"
		{if not tagged "net_rolled"
			{tags add "net_rolled"}
			{with_effector
				{if tagged "cage_up"
					{if rand 0.5
						{if rand 0.25 ("net_tear" args l14 r14 l13 r13 l15 r15 l16 r16)
						else rand 0.33 ("net_tear" args r14 l13 r15 l14 r13 l15 r16 l16)
						else rand 0.5 ("net_tear" args r13 l14 r14 l15 l13 r15 l16 r16)
						else ("net_tear" args l15 r13 l14 r15 r14 l13 r16 l16)
						}
					}
				}
				{with_effector}
			}
		}
	}
)
(define "net_carrier"	;the drone that dives on its own at the marked target
	{"%0_carrier"
		{on contact overload
			{if not volume "control_probe" ("net_dice")}	;every body of the drone counts ("missile", "missile1") but not this one, it reaches a metre around
			{if tagged "net_caught"
				{if not "detonate"
					{set "detonate" 1}
					{spawn "%1" "missile_point" x}
					{with_linked_entity "missile" {delete}}
					{delete}
				}
			else
				{inherited}
			}
		}
	}
)
(define "net_ram"	;the drone that is steered into the tank by hand
	{"%0"
		{on "collide" overload
			("net_dice")
			{if tagged "net_caught"
				{spawn "%1" "basis" x}
				{delete}
			else
				{inherited}
			}
		}
	}
)
("net_carrier" args fpv_drone ex_air_norm2)
("net_carrier" args fpv_drone120 ex_air_norm2)
("net_carrier" args lancet3m_cm ex_air_big)
("net_carrier" args lancet3m_fg ex_air_big)
("net_ram" args fpv_drone ex_air_norm2)
("net_ram" args fpv_drone120 ex_air_norm2)
("net_ram" args lancet3m_cm ex_air_big)
("net_ram" args lancet3m_fg ex_air_big)
