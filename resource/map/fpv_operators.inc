; A portable station flies one drone. The NSO van has four operator seats and rechecks fpv_busy on each pairing and release. A thrown drone has the tag fpv_new, a Sting sting_new (custom3.inc); the nearest free manned station of its kind (prop drone_station, sting_station) of the same player within 100 m takes it,
; both get the tag fpv_pair<n>. Without such a station, or 1 s after the man has left it, the drone gets fpv_refused and falls as an item. The station is free again 3 s after its drone is gone.
; Range on every map: about 100 m around the manned station (115 m straight to the drone, which flies 40 .. 70 m high), 300 m ahead of a directional aerial (150 m around its point, prop fpv_beam), 250 m around an aerial of the Sting (tag fpv_aerial_up), for Sting drones only (prop sting_ukr); 2 s outside: the drone falls.
; Written by _build/carriers.py ; included by the second line of every match map.
; Only the matching van is notified. Ordinary FPV and Sting posts keep their one-channel lock.
(define "nso_van_slots"
    {"effect"
        {selector {source advanced} {ignore_captured_by_user 0}
            {group {select {tag {tag %pair}}}
                {include {prop {prop nso_fpv_van}}}
                {exclude {state {state inactive}}}
            }
        }
        {effect %event}
    }
)
{Helpers
	{triggers
		{"service/fpv_operator/assign0"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "0"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "0"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop drone_station}} {state {state operatable}} {player {player "0"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "0"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop drone_station}} {state {state operatable}} {player {player "0"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove fpv_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop drone_station}} {state {state operatable}} {player {player "0"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "0"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove fpv_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign0"}}
			}
		}
		{"service/fpv_operator/assign_sting0"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag sting_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "0"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag sting_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "0"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop sting_station}} {state {state operatable}} {player {player "0"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "0"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop sting_station}} {state {state operatable}} {player {player "0"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove sting_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop sting_station}} {state {state operatable}} {player {player "0"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "0"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove sting_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign_sting0"}}
			}
		}
		{"service/fpv_operator/assign1"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "1"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "1"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop drone_station}} {state {state operatable}} {player {player "1"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "1"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop drone_station}} {state {state operatable}} {player {player "1"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove fpv_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop drone_station}} {state {state operatable}} {player {player "1"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "1"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove fpv_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign1"}}
			}
		}
		{"service/fpv_operator/assign_sting1"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag sting_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "1"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag sting_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "1"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop sting_station}} {state {state operatable}} {player {player "1"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "1"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop sting_station}} {state {state operatable}} {player {player "1"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove sting_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop sting_station}} {state {state operatable}} {player {player "1"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "1"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove sting_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign_sting1"}}
			}
		}
		{"service/fpv_operator/assign2"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "2"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "2"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop drone_station}} {state {state operatable}} {player {player "2"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "2"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop drone_station}} {state {state operatable}} {player {player "2"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove fpv_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop drone_station}} {state {state operatable}} {player {player "2"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "2"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove fpv_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign2"}}
			}
		}
		{"service/fpv_operator/assign_sting2"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag sting_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "2"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag sting_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "2"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop sting_station}} {state {state operatable}} {player {player "2"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "2"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop sting_station}} {state {state operatable}} {player {player "2"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove sting_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop sting_station}} {state {state operatable}} {player {player "2"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "2"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove sting_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign_sting2"}}
			}
		}
		{"service/fpv_operator/assign3"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "3"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "3"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop drone_station}} {state {state operatable}} {player {player "3"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "3"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop drone_station}} {state {state operatable}} {player {player "3"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove fpv_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop drone_station}} {state {state operatable}} {player {player "3"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "3"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove fpv_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign3"}}
			}
		}
		{"service/fpv_operator/assign_sting3"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag sting_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "3"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag sting_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "3"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop sting_station}} {state {state operatable}} {player {player "3"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "3"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop sting_station}} {state {state operatable}} {player {player "3"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove sting_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop sting_station}} {state {state operatable}} {player {player "3"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "3"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove sting_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign_sting3"}}
			}
		}
		{"service/fpv_operator/assign4"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "4"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "4"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop drone_station}} {state {state operatable}} {player {player "4"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "4"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop drone_station}} {state {state operatable}} {player {player "4"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove fpv_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop drone_station}} {state {state operatable}} {player {player "4"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "4"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove fpv_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign4"}}
			}
		}
		{"service/fpv_operator/assign_sting4"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag sting_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "4"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag sting_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "4"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop sting_station}} {state {state operatable}} {player {player "4"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "4"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop sting_station}} {state {state operatable}} {player {player "4"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove sting_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop sting_station}} {state {state operatable}} {player {player "4"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "4"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove sting_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign_sting4"}}
			}
		}
		{"service/fpv_operator/assign5"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "5"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "5"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop drone_station}} {state {state operatable}} {player {player "5"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "5"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop drone_station}} {state {state operatable}} {player {player "5"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove fpv_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop drone_station}} {state {state operatable}} {player {player "5"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "5"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove fpv_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign5"}}
			}
		}
		{"service/fpv_operator/assign_sting5"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag sting_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "5"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag sting_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "5"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop sting_station}} {state {state operatable}} {player {player "5"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "5"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop sting_station}} {state {state operatable}} {player {player "5"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove sting_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop sting_station}} {state {state operatable}} {player {player "5"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "5"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove sting_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign_sting5"}}
			}
		}
		{"service/fpv_operator/assign6"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "6"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "6"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop drone_station}} {state {state operatable}} {player {player "6"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "6"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop drone_station}} {state {state operatable}} {player {player "6"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove fpv_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop drone_station}} {state {state operatable}} {player {player "6"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "6"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove fpv_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign6"}}
			}
		}
		{"service/fpv_operator/assign_sting6"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag sting_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "6"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag sting_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "6"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop sting_station}} {state {state operatable}} {player {player "6"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "6"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop sting_station}} {state {state operatable}} {player {player "6"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove sting_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop sting_station}} {state {state operatable}} {player {player "6"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "6"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove sting_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign_sting6"}}
			}
		}
		{"service/fpv_operator/assign7"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "7"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "7"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop drone_station}} {state {state operatable}} {player {player "7"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "7"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop drone_station}} {state {state operatable}} {player {player "7"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove fpv_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop drone_station}} {state {state operatable}} {player {player "7"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "7"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove fpv_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign7"}}
			}
		}
		{"service/fpv_operator/assign_sting7"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag sting_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "7"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag sting_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "7"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop sting_station}} {state {state operatable}} {player {player "7"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "7"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop sting_station}} {state {state operatable}} {player {player "7"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove sting_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop sting_station}} {state {state operatable}} {player {player "7"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "7"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove sting_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign_sting7"}}
			}
		}
		{"service/fpv_operator/assign8"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "8"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "8"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop drone_station}} {state {state operatable}} {player {player "8"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "8"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop drone_station}} {state {state operatable}} {player {player "8"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove fpv_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop drone_station}} {state {state operatable}} {player {player "8"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "8"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove fpv_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign8"}}
			}
		}
		{"service/fpv_operator/assign_sting8"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag sting_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "8"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag sting_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "8"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop sting_station}} {state {state operatable}} {player {player "8"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "8"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop sting_station}} {state {state operatable}} {player {player "8"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove sting_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop sting_station}} {state {state operatable}} {player {player "8"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "8"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove sting_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign_sting8"}}
			}
		}
		{"service/fpv_operator/assign9"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "9"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "9"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop drone_station}} {state {state operatable}} {player {player "9"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "9"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop drone_station}} {state {state operatable}} {player {player "9"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove fpv_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop drone_station}} {state {state operatable}} {player {player "9"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "9"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove fpv_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign9"}}
			}
		}
		{"service/fpv_operator/assign_sting9"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag sting_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "9"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag sting_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "9"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop sting_station}} {state {state operatable}} {player {player "9"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "9"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop sting_station}} {state {state operatable}} {player {player "9"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove sting_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop sting_station}} {state {state operatable}} {player {player "9"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "9"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove sting_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign_sting9"}}
			}
		}
		{"service/fpv_operator/assign10"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "10"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "10"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop drone_station}} {state {state operatable}} {player {player "10"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "10"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop drone_station}} {state {state operatable}} {player {player "10"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove fpv_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop drone_station}} {state {state operatable}} {player {player "10"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "10"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove fpv_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign10"}}
			}
		}
		{"service/fpv_operator/assign_sting10"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag sting_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "10"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag sting_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "10"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop sting_station}} {state {state operatable}} {player {player "10"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "10"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop sting_station}} {state {state operatable}} {player {player "10"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove sting_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop sting_station}} {state {state operatable}} {player {player "10"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "10"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove sting_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign_sting10"}}
			}
		}
		{"service/fpv_operator/assign11"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "11"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "11"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop drone_station}} {state {state operatable}} {player {player "11"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "11"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop drone_station}} {state {state operatable}} {player {player "11"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove fpv_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop drone_station}} {state {state operatable}} {player {player "11"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "11"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove fpv_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign11"}}
			}
		}
		{"service/fpv_operator/assign_sting11"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag sting_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "11"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag sting_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "11"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop sting_station}} {state {state operatable}} {player {player "11"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "11"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop sting_station}} {state {state operatable}} {player {player "11"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove sting_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop sting_station}} {state {state operatable}} {player {player "11"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "11"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove sting_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign_sting11"}}
			}
		}
		{"service/fpv_operator/assign12"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "12"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "12"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop drone_station}} {state {state operatable}} {player {player "12"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "12"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop drone_station}} {state {state operatable}} {player {player "12"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove fpv_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop drone_station}} {state {state operatable}} {player {player "12"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "12"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove fpv_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign12"}}
			}
		}
		{"service/fpv_operator/assign_sting12"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag sting_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "12"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag sting_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "12"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop sting_station}} {state {state operatable}} {player {player "12"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "12"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop sting_station}} {state {state operatable}} {player {player "12"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove sting_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop sting_station}} {state {state operatable}} {player {player "12"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "12"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove sting_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign_sting12"}}
			}
		}
		{"service/fpv_operator/assign13"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "13"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "13"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop drone_station}} {state {state operatable}} {player {player "13"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "13"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop drone_station}} {state {state operatable}} {player {player "13"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove fpv_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop drone_station}} {state {state operatable}} {player {player "13"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "13"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove fpv_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign13"}}
			}
		}
		{"service/fpv_operator/assign_sting13"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag sting_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "13"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag sting_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "13"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop sting_station}} {state {state operatable}} {player {player "13"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "13"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop sting_station}} {state {state operatable}} {player {player "13"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove sting_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop sting_station}} {state {state operatable}} {player {player "13"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "13"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove sting_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign_sting13"}}
			}
		}
		{"service/fpv_operator/assign14"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "14"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "14"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop drone_station}} {state {state operatable}} {player {player "14"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "14"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop drone_station}} {state {state operatable}} {player {player "14"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove fpv_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop drone_station}} {state {state operatable}} {player {player "14"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "14"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove fpv_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign14"}}
			}
		}
		{"service/fpv_operator/assign_sting14"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag sting_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "14"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag sting_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "14"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop sting_station}} {state {state operatable}} {player {player "14"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "14"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop sting_station}} {state {state operatable}} {player {player "14"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove sting_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop sting_station}} {state {state operatable}} {player {player "14"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "14"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove sting_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign_sting14"}}
			}
		}
		{"service/fpv_operator/assign15"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "15"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "15"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop drone_station}} {state {state operatable}} {player {player "15"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "15"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop drone_station}} {state {state operatable}} {player {player "15"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove fpv_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop drone_station}} {state {state operatable}} {player {player "15"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "15"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove fpv_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign15"}}
			}
		}
		{"service/fpv_operator/assign_sting15"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag sting_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "15"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag sting_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "15"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop sting_station}} {state {state operatable}} {player {player "15"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "15"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop sting_station}} {state {state operatable}} {player {player "15"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove sting_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop sting_station}} {state {state operatable}} {player {player "15"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "15"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove sting_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign_sting15"}}
			}
		}
		{"service/fpv_operator/assign16"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "16"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "16"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop drone_station}} {state {state operatable}} {player {player "16"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "16"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop drone_station}} {state {state operatable}} {player {player "16"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove fpv_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop drone_station}} {state {state operatable}} {player {player "16"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "16"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove fpv_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign16"}}
			}
		}
		{"service/fpv_operator/assign_sting16"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag sting_new}}}
								{include {prop {prop smalluav_fpv}} {player {player "16"}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
				}
			}
			{actions
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag sting_new}}}
										{include {prop {prop smalluav_fpv}} {player {player "16"}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop sting_station}} {state {state operatable}} {player {player "16"}}}
										{exclude {tag {tag fpv_busy}}}
									}
							}
							{distance 100}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "16"}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{include {prop {prop sting_station}} {state {state operatable}} {player {player "16"}}}
												{exclude {tag {tag fpv_busy}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_now}
							{tag_remove sting_new}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop sting_station}} {state {state operatable}} {player {player "16"}}}
									{exclude {tag {tag fpv_busy}}}
								}
								{sort
									{type entity}
									{entity
											{source advanced}
											{ignore_captured_by_user 0}
											{group
												{select {tag {tag fpv_now}}}
											}
									}
								}
								{amount 1}
							}
							{tag_add fpv_me}
						}
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_me}}}
								}
							}
							{tag_add fpv_busy}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag sting_new}}}
									{include {prop {prop smalluav_fpv}} {player {player "16"}}}
								}
							}
							{tag_add fpv_refused}
							{tag_remove sting_new}
						}
					}
				}
				{"delay" {time 0.1}}
				{"trigger" {name "service/fpv_operator/assign_sting16"}}
			}
		}
		{"service/fpv_operator/pair1"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair1}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair1}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair1}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair1) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair1"}}
			}
		}
		{"service/fpv_operator/free1"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair1}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair1}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair1}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair1) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair1}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair1}
				}
				{"trigger" {name "service/fpv_operator/free1"}}
			}
		}
		{"service/fpv_operator/lost1"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair1}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair1}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair1}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair1}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost1"}}
			}
		}
		{"service/fpv_operator/pair2"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair2}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair2}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair2}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair2) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair2"}}
			}
		}
		{"service/fpv_operator/free2"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair2}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair2}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair2}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair2) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair2}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair2}
				}
				{"trigger" {name "service/fpv_operator/free2"}}
			}
		}
		{"service/fpv_operator/lost2"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair2}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair2}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair2}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair2}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost2"}}
			}
		}
		{"service/fpv_operator/pair3"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair3}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair3}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair3}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair3) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair3"}}
			}
		}
		{"service/fpv_operator/free3"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair3}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair3}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair3}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair3) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair3}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair3}
				}
				{"trigger" {name "service/fpv_operator/free3"}}
			}
		}
		{"service/fpv_operator/lost3"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair3}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair3}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair3}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair3}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost3"}}
			}
		}
		{"service/fpv_operator/pair4"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair4}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair4}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair4}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair4) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair4"}}
			}
		}
		{"service/fpv_operator/free4"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair4}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair4}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair4}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair4) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair4}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair4}
				}
				{"trigger" {name "service/fpv_operator/free4"}}
			}
		}
		{"service/fpv_operator/lost4"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair4}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair4}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair4}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair4}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost4"}}
			}
		}
		{"service/fpv_operator/pair5"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair5}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair5}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair5}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair5) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair5"}}
			}
		}
		{"service/fpv_operator/free5"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair5}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair5}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair5}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair5) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair5}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair5}
				}
				{"trigger" {name "service/fpv_operator/free5"}}
			}
		}
		{"service/fpv_operator/lost5"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair5}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair5}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair5}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair5}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost5"}}
			}
		}
		{"service/fpv_operator/pair6"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair6}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair6}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair6}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair6) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair6"}}
			}
		}
		{"service/fpv_operator/free6"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair6}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair6}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair6}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair6) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair6}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair6}
				}
				{"trigger" {name "service/fpv_operator/free6"}}
			}
		}
		{"service/fpv_operator/lost6"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair6}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair6}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair6}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair6}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost6"}}
			}
		}
		{"service/fpv_operator/pair7"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair7}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair7}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair7}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair7) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair7"}}
			}
		}
		{"service/fpv_operator/free7"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair7}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair7}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair7}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair7) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair7}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair7}
				}
				{"trigger" {name "service/fpv_operator/free7"}}
			}
		}
		{"service/fpv_operator/lost7"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair7}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair7}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair7}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair7}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost7"}}
			}
		}
		{"service/fpv_operator/pair8"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair8}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair8}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair8}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair8) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair8"}}
			}
		}
		{"service/fpv_operator/free8"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair8}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair8}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair8}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair8) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair8}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair8}
				}
				{"trigger" {name "service/fpv_operator/free8"}}
			}
		}
		{"service/fpv_operator/lost8"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair8}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair8}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair8}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair8}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost8"}}
			}
		}
		{"service/fpv_operator/pair9"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair9}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair9}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair9}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair9) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair9"}}
			}
		}
		{"service/fpv_operator/free9"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair9}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair9}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair9}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair9) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair9}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair9}
				}
				{"trigger" {name "service/fpv_operator/free9"}}
			}
		}
		{"service/fpv_operator/lost9"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair9}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair9}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair9}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair9}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost9"}}
			}
		}
		{"service/fpv_operator/pair10"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair10}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair10}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair10}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair10) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair10"}}
			}
		}
		{"service/fpv_operator/free10"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair10}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair10}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair10}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair10) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair10}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair10}
				}
				{"trigger" {name "service/fpv_operator/free10"}}
			}
		}
		{"service/fpv_operator/lost10"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair10}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair10}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair10}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair10}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost10"}}
			}
		}
		{"service/fpv_operator/pair11"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair11}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair11}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair11}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair11) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair11"}}
			}
		}
		{"service/fpv_operator/free11"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair11}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair11}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair11}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair11) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair11}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair11}
				}
				{"trigger" {name "service/fpv_operator/free11"}}
			}
		}
		{"service/fpv_operator/lost11"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair11}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair11}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair11}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair11}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost11"}}
			}
		}
		{"service/fpv_operator/pair12"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair12}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair12}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair12}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair12) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair12"}}
			}
		}
		{"service/fpv_operator/free12"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair12}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair12}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair12}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair12) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair12}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair12}
				}
				{"trigger" {name "service/fpv_operator/free12"}}
			}
		}
		{"service/fpv_operator/lost12"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair12}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair12}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair12}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair12}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost12"}}
			}
		}
		{"service/fpv_operator/pair13"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair13}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair13}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair13}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair13) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair13"}}
			}
		}
		{"service/fpv_operator/free13"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair13}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair13}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair13}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair13) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair13}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair13}
				}
				{"trigger" {name "service/fpv_operator/free13"}}
			}
		}
		{"service/fpv_operator/lost13"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair13}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair13}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair13}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair13}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost13"}}
			}
		}
		{"service/fpv_operator/pair14"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair14}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair14}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair14}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair14) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair14"}}
			}
		}
		{"service/fpv_operator/free14"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair14}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair14}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair14}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair14) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair14}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair14}
				}
				{"trigger" {name "service/fpv_operator/free14"}}
			}
		}
		{"service/fpv_operator/lost14"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair14}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair14}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair14}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair14}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost14"}}
			}
		}
		{"service/fpv_operator/pair15"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair15}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair15}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair15}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair15) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair15"}}
			}
		}
		{"service/fpv_operator/free15"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair15}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair15}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair15}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair15) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair15}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair15}
				}
				{"trigger" {name "service/fpv_operator/free15"}}
			}
		}
		{"service/fpv_operator/lost15"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair15}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair15}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair15}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair15}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost15"}}
			}
		}
		{"service/fpv_operator/pair16"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair16}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair16}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair16}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair16) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair16"}}
			}
		}
		{"service/fpv_operator/free16"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair16}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair16}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair16}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair16) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair16}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair16}
				}
				{"trigger" {name "service/fpv_operator/free16"}}
			}
		}
		{"service/fpv_operator/lost16"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair16}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair16}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair16}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair16}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost16"}}
			}
		}
		{"service/fpv_operator/pair17"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair17}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair17}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair17}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair17) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair17"}}
			}
		}
		{"service/fpv_operator/free17"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair17}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair17}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair17}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair17) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair17}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair17}
				}
				{"trigger" {name "service/fpv_operator/free17"}}
			}
		}
		{"service/fpv_operator/lost17"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair17}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair17}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair17}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair17}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost17"}}
			}
		}
		{"service/fpv_operator/pair18"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair18}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair18}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair18}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair18) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair18"}}
			}
		}
		{"service/fpv_operator/free18"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair18}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair18}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair18}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair18) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair18}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair18}
				}
				{"trigger" {name "service/fpv_operator/free18"}}
			}
		}
		{"service/fpv_operator/lost18"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair18}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair18}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair18}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair18}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost18"}}
			}
		}
		{"service/fpv_operator/pair19"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair19}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair19}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair19}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair19) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair19"}}
			}
		}
		{"service/fpv_operator/free19"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair19}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair19}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair19}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair19) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair19}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair19}
				}
				{"trigger" {name "service/fpv_operator/free19"}}
			}
		}
		{"service/fpv_operator/lost19"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair19}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair19}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair19}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair19}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost19"}}
			}
		}
		{"service/fpv_operator/pair20"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair20}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair20}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair20}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair20) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair20"}}
			}
		}
		{"service/fpv_operator/free20"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair20}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair20}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair20}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair20) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair20}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair20}
				}
				{"trigger" {name "service/fpv_operator/free20"}}
			}
		}
		{"service/fpv_operator/lost20"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair20}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair20}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair20}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair20}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost20"}}
			}
		}
		{"service/fpv_operator/pair21"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair21}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair21}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair21}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair21) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair21"}}
			}
		}
		{"service/fpv_operator/free21"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair21}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair21}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair21}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair21) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair21}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair21}
				}
				{"trigger" {name "service/fpv_operator/free21"}}
			}
		}
		{"service/fpv_operator/lost21"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair21}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair21}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair21}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair21}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost21"}}
			}
		}
		{"service/fpv_operator/pair22"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair22}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair22}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair22}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair22) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair22"}}
			}
		}
		{"service/fpv_operator/free22"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair22}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair22}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair22}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair22) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair22}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair22}
				}
				{"trigger" {name "service/fpv_operator/free22"}}
			}
		}
		{"service/fpv_operator/lost22"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair22}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair22}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair22}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair22}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost22"}}
			}
		}
		{"service/fpv_operator/pair23"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair23}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair23}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair23}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair23) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair23"}}
			}
		}
		{"service/fpv_operator/free23"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair23}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair23}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair23}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair23) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair23}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair23}
				}
				{"trigger" {name "service/fpv_operator/free23"}}
			}
		}
		{"service/fpv_operator/lost23"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair23}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair23}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair23}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair23}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost23"}}
			}
		}
		{"service/fpv_operator/pair24"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_now}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair24}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_now}}}
						}
					}
					{tag_add fpv_pair24}
					{tag_remove fpv_now}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_me}}}
						}
					}
					{tag_add fpv_pair24}
					{tag_remove fpv_me}
				}
				("nso_van_slots" pair(fpv_pair24) event(nso_van_update))
				{"trigger" {name "service/fpv_operator/pair24"}}
			}
		}
		{"service/fpv_operator/free24"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair24}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair24}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair24}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_busy}
				}
				("nso_van_slots" pair(fpv_pair24) event(nso_van_release))
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_pair24}}}
							{exclude {prop {prop smalluav_fpv}}}
						}
					}
					{tag_remove fpv_pair24}
				}
				{"trigger" {name "service/fpv_operator/free24"}}
			}
		}
		{"service/fpv_operator/lost24"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair24}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair24}}}
								{include {state {state operatable}}}
								{exclude {prop {prop smalluav_fpv}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 1}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair24}}}
									{include {state {state operatable}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
							}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair24}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/lost24"}}
			}
		}
		{"service/fpv_operator/far1"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair1}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair1}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair1}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair1}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair1}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair1}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair1}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair1}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair1}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair1}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far1"}}
			}
		}
		{"service/fpv_operator/far2"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair2}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair2}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair2}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair2}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair2}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair2}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair2}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair2}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair2}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair2}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far2"}}
			}
		}
		{"service/fpv_operator/far3"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair3}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair3}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair3}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair3}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair3}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair3}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair3}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair3}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair3}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair3}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far3"}}
			}
		}
		{"service/fpv_operator/far4"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair4}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair4}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair4}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair4}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair4}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair4}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair4}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair4}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair4}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair4}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far4"}}
			}
		}
		{"service/fpv_operator/far5"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair5}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair5}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair5}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair5}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair5}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair5}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair5}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair5}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair5}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair5}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far5"}}
			}
		}
		{"service/fpv_operator/far6"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair6}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair6}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair6}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair6}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair6}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair6}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair6}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair6}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair6}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair6}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far6"}}
			}
		}
		{"service/fpv_operator/far7"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair7}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair7}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair7}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair7}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair7}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair7}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair7}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair7}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair7}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair7}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far7"}}
			}
		}
		{"service/fpv_operator/far8"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair8}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair8}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair8}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair8}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair8}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair8}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair8}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair8}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair8}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair8}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far8"}}
			}
		}
		{"service/fpv_operator/far9"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair9}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair9}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair9}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair9}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair9}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair9}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair9}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair9}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair9}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair9}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far9"}}
			}
		}
		{"service/fpv_operator/far10"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair10}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair10}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair10}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair10}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair10}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair10}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair10}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair10}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair10}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair10}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far10"}}
			}
		}
		{"service/fpv_operator/far11"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair11}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair11}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair11}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair11}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair11}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair11}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair11}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair11}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair11}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair11}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far11"}}
			}
		}
		{"service/fpv_operator/far12"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair12}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair12}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair12}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair12}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair12}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair12}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair12}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair12}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair12}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair12}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far12"}}
			}
		}
		{"service/fpv_operator/far13"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair13}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair13}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair13}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair13}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair13}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair13}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair13}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair13}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair13}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair13}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far13"}}
			}
		}
		{"service/fpv_operator/far14"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair14}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair14}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair14}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair14}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair14}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair14}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair14}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair14}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair14}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair14}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far14"}}
			}
		}
		{"service/fpv_operator/far15"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair15}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair15}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair15}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair15}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair15}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair15}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair15}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair15}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair15}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair15}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far15"}}
			}
		}
		{"service/fpv_operator/far16"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair16}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair16}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair16}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair16}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair16}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair16}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair16}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair16}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair16}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair16}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far16"}}
			}
		}
		{"service/fpv_operator/far17"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair17}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair17}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair17}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair17}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair17}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair17}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair17}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair17}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair17}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair17}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far17"}}
			}
		}
		{"service/fpv_operator/far18"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair18}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair18}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair18}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair18}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair18}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair18}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair18}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair18}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair18}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair18}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far18"}}
			}
		}
		{"service/fpv_operator/far19"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair19}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair19}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair19}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair19}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair19}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair19}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair19}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair19}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair19}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair19}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far19"}}
			}
		}
		{"service/fpv_operator/far20"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair20}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair20}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair20}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair20}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair20}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair20}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair20}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair20}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair20}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair20}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far20"}}
			}
		}
		{"service/fpv_operator/far21"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair21}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair21}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair21}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair21}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair21}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair21}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair21}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair21}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair21}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair21}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far21"}}
			}
		}
		{"service/fpv_operator/far22"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair22}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair22}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair22}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair22}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair22}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair22}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair22}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair22}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair22}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair22}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far22"}}
			}
		}
		{"service/fpv_operator/far23"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair23}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair23}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair23}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair23}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair23}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair23}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair23}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair23}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair23}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair23}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far23"}}
			}
		}
		{"service/fpv_operator/far24"
			{autoreset}
			{condition
				{expression "1 & !2 & !3 & !4"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{select {tag {tag fpv_pair24}}}
								{include {prop {prop smalluav_fpv}}}
							}
						}
					}
					{"2.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair24}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair24}}}
									{exclude {prop {prop smalluav_fpv}}}
								}
						}
						{distance 115}
					}
					{"3.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair24}}}
									{include {prop {prop smalluav_fpv}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop fpv_beam}} {state {state operatable}}}
								}
						}
						{distance 150}
					}
					{"4.near"
						{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair24}}}
									{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
								}
						}
						{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_aerial_up}}}
								}
						}
						{distance 250}
					}
				}
			}
			{actions
				{"delay" {time 2}}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair24}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair24}}}
										{exclude {prop {prop smalluav_fpv}}}
									}
							}
							{distance 115}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair24}}}
										{include {prop {prop smalluav_fpv}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop fpv_beam}} {state {state operatable}}}
									}
							}
							{distance 150}
						}
						{"delay" {time 0.1}}
					}
					{"case"
						{condition
							{type near}
							{units
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_pair24}}}
										{include {prop {prop smalluav_fpv}} {prop {prop sting_ukr}}}
									}
							}
							{near_to
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{select {tag {tag fpv_aerial_up}}}
									}
							}
							{distance 250}
						}
						{"delay" {time 0.1}}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_pair24}}}
									{include {prop {prop smalluav_fpv}}}
								}
							}
							{tag_add fpv_refused}
						}
					}
				}
				{"trigger" {name "service/fpv_operator/far24"}}
			}
		}
;STUGNA-P BEGIN: remote control of the Stugna-P launcher (panel within 20 m) and reloading only by the man in it. Written by
;Desktop\Blender KK\Stugna-P\_build\stugna_triggers.py; scripts of the launcher: set/interaction_entity/stugna_p_ukr.inc
		{"service/stugna/link0"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "0"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "0"}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
						}
						{amount 1}
					}
					{tag_add stg_cur}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop stugna_pdu}} {state {state operatable}} {player {player "0"}}}
								}
							}
							{distance 19}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_on}
						}
					}
					{"default"
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_off}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_cur}}}
						}
					}
					{tag_add stg_seen}
					{tag_remove stg_cur}
				}
				{"delay" {time 0.05}}
				{"trigger" {name "service/stugna/link0"}}
			}
		}
		{"service/stugna/round0"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "0"}} {tag {tag stg_seen}}}
								{exclude {tag {tag destroyed}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "0"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 0.5}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "0"}} {tag {tag stg_seen}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_seen}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "0"}} {tag {tag stg_nomis}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_nomis}
				}
				{"trigger" {name "service/stugna/round0"}}
			}
		}
		{"service/stugna/load0"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "0"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "0"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
						}
						{amount 1}
					}
					{tag_add stg_ld}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "0"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "0"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "cm" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "cm" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "0"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "0"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "fg" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "fg" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{tag_add stg_nomis}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_ld}}}
						}
					}
					{tag_remove stg_ld}
				}
				{"delay" {time 0.2}}
				{"trigger" {name "service/stugna/load0"}}
			}
		}
		{"service/stugna/link1"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "1"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "1"}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
						}
						{amount 1}
					}
					{tag_add stg_cur}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop stugna_pdu}} {state {state operatable}} {player {player "1"}}}
								}
							}
							{distance 19}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_on}
						}
					}
					{"default"
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_off}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_cur}}}
						}
					}
					{tag_add stg_seen}
					{tag_remove stg_cur}
				}
				{"delay" {time 0.05}}
				{"trigger" {name "service/stugna/link1"}}
			}
		}
		{"service/stugna/round1"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "1"}} {tag {tag stg_seen}}}
								{exclude {tag {tag destroyed}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "1"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 0.5}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "1"}} {tag {tag stg_seen}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_seen}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "1"}} {tag {tag stg_nomis}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_nomis}
				}
				{"trigger" {name "service/stugna/round1"}}
			}
		}
		{"service/stugna/load1"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "1"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "1"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
						}
						{amount 1}
					}
					{tag_add stg_ld}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "1"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "1"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "cm" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "cm" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "1"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "1"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "fg" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "fg" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{tag_add stg_nomis}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_ld}}}
						}
					}
					{tag_remove stg_ld}
				}
				{"delay" {time 0.2}}
				{"trigger" {name "service/stugna/load1"}}
			}
		}
		{"service/stugna/link2"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "2"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "2"}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
						}
						{amount 1}
					}
					{tag_add stg_cur}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop stugna_pdu}} {state {state operatable}} {player {player "2"}}}
								}
							}
							{distance 19}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_on}
						}
					}
					{"default"
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_off}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_cur}}}
						}
					}
					{tag_add stg_seen}
					{tag_remove stg_cur}
				}
				{"delay" {time 0.05}}
				{"trigger" {name "service/stugna/link2"}}
			}
		}
		{"service/stugna/round2"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "2"}} {tag {tag stg_seen}}}
								{exclude {tag {tag destroyed}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "2"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 0.5}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "2"}} {tag {tag stg_seen}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_seen}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "2"}} {tag {tag stg_nomis}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_nomis}
				}
				{"trigger" {name "service/stugna/round2"}}
			}
		}
		{"service/stugna/load2"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "2"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "2"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
						}
						{amount 1}
					}
					{tag_add stg_ld}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "2"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "2"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "cm" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "cm" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "2"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "2"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "fg" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "fg" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{tag_add stg_nomis}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_ld}}}
						}
					}
					{tag_remove stg_ld}
				}
				{"delay" {time 0.2}}
				{"trigger" {name "service/stugna/load2"}}
			}
		}
		{"service/stugna/link3"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "3"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "3"}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
						}
						{amount 1}
					}
					{tag_add stg_cur}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop stugna_pdu}} {state {state operatable}} {player {player "3"}}}
								}
							}
							{distance 19}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_on}
						}
					}
					{"default"
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_off}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_cur}}}
						}
					}
					{tag_add stg_seen}
					{tag_remove stg_cur}
				}
				{"delay" {time 0.05}}
				{"trigger" {name "service/stugna/link3"}}
			}
		}
		{"service/stugna/round3"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "3"}} {tag {tag stg_seen}}}
								{exclude {tag {tag destroyed}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "3"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 0.5}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "3"}} {tag {tag stg_seen}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_seen}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "3"}} {tag {tag stg_nomis}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_nomis}
				}
				{"trigger" {name "service/stugna/round3"}}
			}
		}
		{"service/stugna/load3"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "3"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "3"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
						}
						{amount 1}
					}
					{tag_add stg_ld}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "3"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "3"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "cm" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "cm" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "3"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "3"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "fg" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "fg" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{tag_add stg_nomis}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_ld}}}
						}
					}
					{tag_remove stg_ld}
				}
				{"delay" {time 0.2}}
				{"trigger" {name "service/stugna/load3"}}
			}
		}
		{"service/stugna/link4"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "4"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "4"}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
						}
						{amount 1}
					}
					{tag_add stg_cur}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop stugna_pdu}} {state {state operatable}} {player {player "4"}}}
								}
							}
							{distance 19}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_on}
						}
					}
					{"default"
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_off}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_cur}}}
						}
					}
					{tag_add stg_seen}
					{tag_remove stg_cur}
				}
				{"delay" {time 0.05}}
				{"trigger" {name "service/stugna/link4"}}
			}
		}
		{"service/stugna/round4"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "4"}} {tag {tag stg_seen}}}
								{exclude {tag {tag destroyed}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "4"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 0.5}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "4"}} {tag {tag stg_seen}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_seen}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "4"}} {tag {tag stg_nomis}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_nomis}
				}
				{"trigger" {name "service/stugna/round4"}}
			}
		}
		{"service/stugna/load4"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "4"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "4"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
						}
						{amount 1}
					}
					{tag_add stg_ld}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "4"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "4"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "cm" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "cm" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "4"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "4"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "fg" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "fg" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{tag_add stg_nomis}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_ld}}}
						}
					}
					{tag_remove stg_ld}
				}
				{"delay" {time 0.2}}
				{"trigger" {name "service/stugna/load4"}}
			}
		}
		{"service/stugna/link5"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "5"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "5"}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
						}
						{amount 1}
					}
					{tag_add stg_cur}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop stugna_pdu}} {state {state operatable}} {player {player "5"}}}
								}
							}
							{distance 19}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_on}
						}
					}
					{"default"
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_off}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_cur}}}
						}
					}
					{tag_add stg_seen}
					{tag_remove stg_cur}
				}
				{"delay" {time 0.05}}
				{"trigger" {name "service/stugna/link5"}}
			}
		}
		{"service/stugna/round5"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "5"}} {tag {tag stg_seen}}}
								{exclude {tag {tag destroyed}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "5"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 0.5}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "5"}} {tag {tag stg_seen}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_seen}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "5"}} {tag {tag stg_nomis}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_nomis}
				}
				{"trigger" {name "service/stugna/round5"}}
			}
		}
		{"service/stugna/load5"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "5"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "5"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
						}
						{amount 1}
					}
					{tag_add stg_ld}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "5"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "5"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "cm" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "cm" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "5"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "5"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "fg" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "fg" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{tag_add stg_nomis}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_ld}}}
						}
					}
					{tag_remove stg_ld}
				}
				{"delay" {time 0.2}}
				{"trigger" {name "service/stugna/load5"}}
			}
		}
		{"service/stugna/link6"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "6"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "6"}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
						}
						{amount 1}
					}
					{tag_add stg_cur}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop stugna_pdu}} {state {state operatable}} {player {player "6"}}}
								}
							}
							{distance 19}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_on}
						}
					}
					{"default"
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_off}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_cur}}}
						}
					}
					{tag_add stg_seen}
					{tag_remove stg_cur}
				}
				{"delay" {time 0.05}}
				{"trigger" {name "service/stugna/link6"}}
			}
		}
		{"service/stugna/round6"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "6"}} {tag {tag stg_seen}}}
								{exclude {tag {tag destroyed}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "6"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 0.5}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "6"}} {tag {tag stg_seen}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_seen}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "6"}} {tag {tag stg_nomis}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_nomis}
				}
				{"trigger" {name "service/stugna/round6"}}
			}
		}
		{"service/stugna/load6"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "6"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "6"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
						}
						{amount 1}
					}
					{tag_add stg_ld}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "6"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "6"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "cm" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "cm" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "6"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "6"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "fg" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "fg" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{tag_add stg_nomis}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_ld}}}
						}
					}
					{tag_remove stg_ld}
				}
				{"delay" {time 0.2}}
				{"trigger" {name "service/stugna/load6"}}
			}
		}
		{"service/stugna/link7"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "7"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "7"}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
						}
						{amount 1}
					}
					{tag_add stg_cur}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop stugna_pdu}} {state {state operatable}} {player {player "7"}}}
								}
							}
							{distance 19}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_on}
						}
					}
					{"default"
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_off}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_cur}}}
						}
					}
					{tag_add stg_seen}
					{tag_remove stg_cur}
				}
				{"delay" {time 0.05}}
				{"trigger" {name "service/stugna/link7"}}
			}
		}
		{"service/stugna/round7"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "7"}} {tag {tag stg_seen}}}
								{exclude {tag {tag destroyed}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "7"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 0.5}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "7"}} {tag {tag stg_seen}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_seen}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "7"}} {tag {tag stg_nomis}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_nomis}
				}
				{"trigger" {name "service/stugna/round7"}}
			}
		}
		{"service/stugna/load7"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "7"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "7"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
						}
						{amount 1}
					}
					{tag_add stg_ld}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "7"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "7"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "cm" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "cm" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "7"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "7"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "fg" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "fg" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{tag_add stg_nomis}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_ld}}}
						}
					}
					{tag_remove stg_ld}
				}
				{"delay" {time 0.2}}
				{"trigger" {name "service/stugna/load7"}}
			}
		}
		{"service/stugna/link8"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "8"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "8"}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
						}
						{amount 1}
					}
					{tag_add stg_cur}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop stugna_pdu}} {state {state operatable}} {player {player "8"}}}
								}
							}
							{distance 19}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_on}
						}
					}
					{"default"
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_off}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_cur}}}
						}
					}
					{tag_add stg_seen}
					{tag_remove stg_cur}
				}
				{"delay" {time 0.05}}
				{"trigger" {name "service/stugna/link8"}}
			}
		}
		{"service/stugna/round8"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "8"}} {tag {tag stg_seen}}}
								{exclude {tag {tag destroyed}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "8"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 0.5}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "8"}} {tag {tag stg_seen}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_seen}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "8"}} {tag {tag stg_nomis}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_nomis}
				}
				{"trigger" {name "service/stugna/round8"}}
			}
		}
		{"service/stugna/load8"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "8"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "8"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
						}
						{amount 1}
					}
					{tag_add stg_ld}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "8"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "8"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "cm" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "cm" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "8"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "8"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "fg" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "fg" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{tag_add stg_nomis}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_ld}}}
						}
					}
					{tag_remove stg_ld}
				}
				{"delay" {time 0.2}}
				{"trigger" {name "service/stugna/load8"}}
			}
		}
		{"service/stugna/link9"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "9"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "9"}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
						}
						{amount 1}
					}
					{tag_add stg_cur}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop stugna_pdu}} {state {state operatable}} {player {player "9"}}}
								}
							}
							{distance 19}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_on}
						}
					}
					{"default"
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_off}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_cur}}}
						}
					}
					{tag_add stg_seen}
					{tag_remove stg_cur}
				}
				{"delay" {time 0.05}}
				{"trigger" {name "service/stugna/link9"}}
			}
		}
		{"service/stugna/round9"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "9"}} {tag {tag stg_seen}}}
								{exclude {tag {tag destroyed}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "9"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 0.5}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "9"}} {tag {tag stg_seen}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_seen}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "9"}} {tag {tag stg_nomis}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_nomis}
				}
				{"trigger" {name "service/stugna/round9"}}
			}
		}
		{"service/stugna/load9"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "9"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "9"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
						}
						{amount 1}
					}
					{tag_add stg_ld}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "9"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "9"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "cm" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "cm" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "9"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "9"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "fg" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "fg" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{tag_add stg_nomis}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_ld}}}
						}
					}
					{tag_remove stg_ld}
				}
				{"delay" {time 0.2}}
				{"trigger" {name "service/stugna/load9"}}
			}
		}
		{"service/stugna/link10"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "10"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "10"}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
						}
						{amount 1}
					}
					{tag_add stg_cur}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop stugna_pdu}} {state {state operatable}} {player {player "10"}}}
								}
							}
							{distance 19}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_on}
						}
					}
					{"default"
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_off}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_cur}}}
						}
					}
					{tag_add stg_seen}
					{tag_remove stg_cur}
				}
				{"delay" {time 0.05}}
				{"trigger" {name "service/stugna/link10"}}
			}
		}
		{"service/stugna/round10"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "10"}} {tag {tag stg_seen}}}
								{exclude {tag {tag destroyed}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "10"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 0.5}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "10"}} {tag {tag stg_seen}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_seen}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "10"}} {tag {tag stg_nomis}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_nomis}
				}
				{"trigger" {name "service/stugna/round10"}}
			}
		}
		{"service/stugna/load10"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "10"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "10"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
						}
						{amount 1}
					}
					{tag_add stg_ld}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "10"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "10"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "cm" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "cm" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "10"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "10"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "fg" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "fg" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{tag_add stg_nomis}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_ld}}}
						}
					}
					{tag_remove stg_ld}
				}
				{"delay" {time 0.2}}
				{"trigger" {name "service/stugna/load10"}}
			}
		}
		{"service/stugna/link11"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "11"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "11"}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
						}
						{amount 1}
					}
					{tag_add stg_cur}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop stugna_pdu}} {state {state operatable}} {player {player "11"}}}
								}
							}
							{distance 19}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_on}
						}
					}
					{"default"
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_off}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_cur}}}
						}
					}
					{tag_add stg_seen}
					{tag_remove stg_cur}
				}
				{"delay" {time 0.05}}
				{"trigger" {name "service/stugna/link11"}}
			}
		}
		{"service/stugna/round11"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "11"}} {tag {tag stg_seen}}}
								{exclude {tag {tag destroyed}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "11"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 0.5}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "11"}} {tag {tag stg_seen}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_seen}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "11"}} {tag {tag stg_nomis}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_nomis}
				}
				{"trigger" {name "service/stugna/round11"}}
			}
		}
		{"service/stugna/load11"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "11"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "11"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
						}
						{amount 1}
					}
					{tag_add stg_ld}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "11"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "11"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "cm" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "cm" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "11"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "11"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "fg" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "fg" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{tag_add stg_nomis}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_ld}}}
						}
					}
					{tag_remove stg_ld}
				}
				{"delay" {time 0.2}}
				{"trigger" {name "service/stugna/load11"}}
			}
		}
		{"service/stugna/link12"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "12"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "12"}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
						}
						{amount 1}
					}
					{tag_add stg_cur}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop stugna_pdu}} {state {state operatable}} {player {player "12"}}}
								}
							}
							{distance 19}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_on}
						}
					}
					{"default"
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_off}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_cur}}}
						}
					}
					{tag_add stg_seen}
					{tag_remove stg_cur}
				}
				{"delay" {time 0.05}}
				{"trigger" {name "service/stugna/link12"}}
			}
		}
		{"service/stugna/round12"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "12"}} {tag {tag stg_seen}}}
								{exclude {tag {tag destroyed}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "12"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 0.5}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "12"}} {tag {tag stg_seen}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_seen}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "12"}} {tag {tag stg_nomis}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_nomis}
				}
				{"trigger" {name "service/stugna/round12"}}
			}
		}
		{"service/stugna/load12"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "12"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "12"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
						}
						{amount 1}
					}
					{tag_add stg_ld}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "12"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "12"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "cm" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "cm" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "12"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "12"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "fg" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "fg" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{tag_add stg_nomis}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_ld}}}
						}
					}
					{tag_remove stg_ld}
				}
				{"delay" {time 0.2}}
				{"trigger" {name "service/stugna/load12"}}
			}
		}
		{"service/stugna/link13"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "13"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "13"}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
						}
						{amount 1}
					}
					{tag_add stg_cur}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop stugna_pdu}} {state {state operatable}} {player {player "13"}}}
								}
							}
							{distance 19}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_on}
						}
					}
					{"default"
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_off}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_cur}}}
						}
					}
					{tag_add stg_seen}
					{tag_remove stg_cur}
				}
				{"delay" {time 0.05}}
				{"trigger" {name "service/stugna/link13"}}
			}
		}
		{"service/stugna/round13"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "13"}} {tag {tag stg_seen}}}
								{exclude {tag {tag destroyed}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "13"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 0.5}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "13"}} {tag {tag stg_seen}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_seen}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "13"}} {tag {tag stg_nomis}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_nomis}
				}
				{"trigger" {name "service/stugna/round13"}}
			}
		}
		{"service/stugna/load13"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "13"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "13"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
						}
						{amount 1}
					}
					{tag_add stg_ld}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "13"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "13"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "cm" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "cm" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "13"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "13"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "fg" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "fg" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{tag_add stg_nomis}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_ld}}}
						}
					}
					{tag_remove stg_ld}
				}
				{"delay" {time 0.2}}
				{"trigger" {name "service/stugna/load13"}}
			}
		}
		{"service/stugna/link14"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "14"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "14"}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
						}
						{amount 1}
					}
					{tag_add stg_cur}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop stugna_pdu}} {state {state operatable}} {player {player "14"}}}
								}
							}
							{distance 19}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_on}
						}
					}
					{"default"
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_off}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_cur}}}
						}
					}
					{tag_add stg_seen}
					{tag_remove stg_cur}
				}
				{"delay" {time 0.05}}
				{"trigger" {name "service/stugna/link14"}}
			}
		}
		{"service/stugna/round14"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "14"}} {tag {tag stg_seen}}}
								{exclude {tag {tag destroyed}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "14"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 0.5}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "14"}} {tag {tag stg_seen}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_seen}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "14"}} {tag {tag stg_nomis}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_nomis}
				}
				{"trigger" {name "service/stugna/round14"}}
			}
		}
		{"service/stugna/load14"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "14"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "14"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
						}
						{amount 1}
					}
					{tag_add stg_ld}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "14"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "14"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "cm" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "cm" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "14"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "14"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "fg" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "fg" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{tag_add stg_nomis}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_ld}}}
						}
					}
					{tag_remove stg_ld}
				}
				{"delay" {time 0.2}}
				{"trigger" {name "service/stugna/load14"}}
			}
		}
		{"service/stugna/link15"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "15"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "15"}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
						}
						{amount 1}
					}
					{tag_add stg_cur}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop stugna_pdu}} {state {state operatable}} {player {player "15"}}}
								}
							}
							{distance 19}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_on}
						}
					}
					{"default"
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_off}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_cur}}}
						}
					}
					{tag_add stg_seen}
					{tag_remove stg_cur}
				}
				{"delay" {time 0.05}}
				{"trigger" {name "service/stugna/link15"}}
			}
		}
		{"service/stugna/round15"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "15"}} {tag {tag stg_seen}}}
								{exclude {tag {tag destroyed}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "15"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 0.5}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "15"}} {tag {tag stg_seen}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_seen}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "15"}} {tag {tag stg_nomis}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_nomis}
				}
				{"trigger" {name "service/stugna/round15"}}
			}
		}
		{"service/stugna/load15"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "15"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "15"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
						}
						{amount 1}
					}
					{tag_add stg_ld}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "15"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "15"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "cm" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "cm" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "15"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "15"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "fg" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "fg" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{tag_add stg_nomis}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_ld}}}
						}
					}
					{tag_remove stg_ld}
				}
				{"delay" {time 0.2}}
				{"trigger" {name "service/stugna/load15"}}
			}
		}
		{"service/stugna/link16"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "16"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "16"}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
						}
						{amount 1}
					}
					{tag_add stg_cur}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop stugna_pdu}} {state {state operatable}} {player {player "16"}}}
								}
							}
							{distance 19}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_on}
						}
					}
					{"default"
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_cur}}}
								}
							}
							{effect stugna_link_off}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_cur}}}
						}
					}
					{tag_add stg_seen}
					{tag_remove stg_cur}
				}
				{"delay" {time 0.05}}
				{"trigger" {name "service/stugna/link16"}}
			}
		}
		{"service/stugna/round16"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "16"}} {tag {tag stg_seen}}}
								{exclude {tag {tag destroyed}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "16"}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_seen}}}
							}
						}
					}
				}
			}
			{actions
				{"delay" {time 0.5}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "16"}} {tag {tag stg_seen}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_seen}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "16"}} {tag {tag stg_nomis}}}
							{exclude {tag {tag destroyed}}}
						}
					}
					{tag_remove stg_nomis}
				}
				{"trigger" {name "service/stugna/round16"}}
			}
		}
		{"service/stugna/load16"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop stugna_launcher}} {player {player "16"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
								{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop stugna_launcher}} {player {player "16"}} {tag {tag stg_manned}} {tag {tag stg_empty}}}
							{exclude {tag {tag destroyed}} {tag {tag stg_nomis}} {with_item {type existance} {item p2c}}}
						}
						{amount 1}
					}
					{tag_add stg_ld}
				}
				{"switch"
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "16"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "16"}} {with_item {type existance} {item p2c cm}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "cm" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "cm" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"case"
						{condition
							{type near}
							{units
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "16"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
							}
							{near_to
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{distance 1}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {player {player "16"}} {with_item {type existance} {item p2c fg}}}
									{exclude {prop {prop vehicle}}}
								}
								{sort
									{type entity}
									{entity
										{source advanced}
										{ignore_captured_by_user 0}
										{group
											{select {tag {tag stg_ld}}}
										}
									}
								}
								{amount 1}
							}
							{action remove}
							{item "p2c" "fg" "ammo"}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{action add}
							{item "p2c" "fg" "ammo"}
						}
						{"effect"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{effect stugna_fed}
						}
					}
					{"default"
						{"entity_state"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag stg_ld}}}
								}
							}
							{tag_add stg_nomis}
						}
					}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag stg_ld}}}
						}
					}
					{tag_remove stg_ld}
				}
				{"delay" {time 0.2}}
				{"trigger" {name "service/stugna/load16"}}
			}
		}
;STUGNA-P END
;FPV-DROP BEGIN: a station or an aerial in a pack goes onto the ground at once. Written by Desktop\Blender KK\Stugna-P\_fpv\fpv_patch.py
		{"service/fpv_gear/drop_drone_station_fpv"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop human}} {with_item {type existance} {item drone_station_fpv}}}
								{exclude {prop {prop vehicle}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop human}} {with_item {type existance} {item drone_station_fpv}}}
							{exclude {prop {prop vehicle}}}
						}
						{amount 1}
					}
					{tag_add fpv_drop}
				}
				{"inventory"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_drop}}}
						}
					}
					{action take}
					{item "drone_station_fpv"}
				}
				{"delay" {time 0.5}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_drop}}}
									{include {with_item {type using} {item drone_station_fpv}}}
								}
							}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_drop}}}
									{include {with_item {type using} {item drone_station_fpv}}}
								}
							}
							{action drop}
						}
					}
					{"default"
						{"delay" {time 0.01}}
					}
				}
				{"delay" {time 0.3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_drop}}}
						}
					}
					{tag_remove fpv_drop}
				}
				{"delay" {time 0.2}}
				{"trigger" {name "service/fpv_gear/drop_drone_station_fpv"}}
			}
		}
		{"service/fpv_gear/drop_drone_station_ukr"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop human}} {with_item {type existance} {item drone_station_ukr}}}
								{exclude {prop {prop vehicle}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop human}} {with_item {type existance} {item drone_station_ukr}}}
							{exclude {prop {prop vehicle}}}
						}
						{amount 1}
					}
					{tag_add fpv_drop}
				}
				{"inventory"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_drop}}}
						}
					}
					{action take}
					{item "drone_station_ukr"}
				}
				{"delay" {time 0.5}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_drop}}}
									{include {with_item {type using} {item drone_station_ukr}}}
								}
							}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_drop}}}
									{include {with_item {type using} {item drone_station_ukr}}}
								}
							}
							{action drop}
						}
					}
					{"default"
						{"delay" {time 0.01}}
					}
				}
				{"delay" {time 0.3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_drop}}}
						}
					}
					{tag_remove fpv_drop}
				}
				{"delay" {time 0.2}}
				{"trigger" {name "service/fpv_gear/drop_drone_station_ukr"}}
			}
		}
		{"service/fpv_gear/drop_drone_antenna_fpv_ukr"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop human}} {with_item {type existance} {item drone_antenna_fpv_ukr}}}
								{exclude {prop {prop vehicle}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop human}} {with_item {type existance} {item drone_antenna_fpv_ukr}}}
							{exclude {prop {prop vehicle}}}
						}
						{amount 1}
					}
					{tag_add fpv_drop}
				}
				{"inventory"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_drop}}}
						}
					}
					{action take}
					{item "drone_antenna_fpv_ukr"}
				}
				{"delay" {time 0.5}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_drop}}}
									{include {with_item {type using} {item drone_antenna_fpv_ukr}}}
								}
							}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_drop}}}
									{include {with_item {type using} {item drone_antenna_fpv_ukr}}}
								}
							}
							{action drop}
						}
					}
					{"default"
						{"delay" {time 0.01}}
					}
				}
				{"delay" {time 0.3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_drop}}}
						}
					}
					{tag_remove fpv_drop}
				}
				{"delay" {time 0.2}}
				{"trigger" {name "service/fpv_gear/drop_drone_antenna_fpv_ukr"}}
			}
		}
		{"service/fpv_gear/drop_drone_antenna_ukr"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop human}} {with_item {type existance} {item drone_antenna_ukr}}}
								{exclude {prop {prop vehicle}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop human}} {with_item {type existance} {item drone_antenna_ukr}}}
							{exclude {prop {prop vehicle}}}
						}
						{amount 1}
					}
					{tag_add fpv_drop}
				}
				{"inventory"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_drop}}}
						}
					}
					{action take}
					{item "drone_antenna_ukr"}
				}
				{"delay" {time 0.5}}
				{"switch"
					{"case"
						{condition
							{type entities}
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_drop}}}
									{include {with_item {type using} {item drone_antenna_ukr}}}
								}
							}
						}
						{"inventory"
							{selector
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{select {tag {tag fpv_drop}}}
									{include {with_item {type using} {item drone_antenna_ukr}}}
								}
							}
							{action drop}
						}
					}
					{"default"
						{"delay" {time 0.01}}
					}
				}
				{"delay" {time 0.3}}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{select {tag {tag fpv_drop}}}
						}
					}
					{tag_remove fpv_drop}
				}
				{"delay" {time 0.2}}
				{"trigger" {name "service/fpv_gear/drop_drone_antenna_ukr"}}
			}
		}
;FPV-DROP END
;LELEKA BEGIN: link of the Leleka-100M2 (prop leleka_uav) with its manned ground station (prop leleka_gcs) of the same player, 400 m. Written by
;Desktop\Blender KK\Leleka-100M2\_build\leleka_triggers.py; scripts of the drone and the catapult: set/interaction_entity/leleka_ukr.inc
		{"service/leleka/lost1"
			{autoreset}
			{condition
				{expression "2 & !1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "1"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "1"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
								{mode farthest}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "1"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 400}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "1"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "1"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "1"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{effect leleka_lost}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "1"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "1"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{tag_add smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{remove select}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{effect reset_manual_control}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lost1"}}
			}
		}
		{"service/leleka/back1"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "1"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "1"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 380}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "1"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_link}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "1"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{tag_remove smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "1"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
					}
					{add select}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/back1"}}
			}
		}
		{"service/leleka/goc1"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "1"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_cat}} {player {player "1"}}}
							{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/goc1"}}
			}
		}
		{"service/leleka/gos1"
			{autoreset}
			{condition
				{expression "1 & !2 & 3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "1"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "1"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "1"}}}
							{exclude {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/gos1"}}
			}
		}
		{"service/leleka/land1"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_cat}} {player {player "1"}}}
										{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "1"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_cat}} {player {player "1"}}}
									{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/land1"}}
			}
		}
		{"service/leleka/lands1"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "1"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "1"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "1"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "1"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lands1"}}
			}
		}
		{"service/leleka/none1"
			{autoreset}
			{condition
				{expression "1 & !2 & !3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "1"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "1"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/none1"}}
			}
		}
		{"service/leleka/orphan1"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "1"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
						}
					}
					{tag_add leleka_orphan}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/orphan1"}}
			}
		}
		{"service/leleka/adopt1"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag leleka_orphan}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "1"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_adopt}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "1"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{tag_remove leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/adopt1"}}
			}
		}
		{"service/leleka/lost2"
			{autoreset}
			{condition
				{expression "2 & !1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "2"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "2"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
								{mode farthest}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "2"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 400}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "2"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "2"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "2"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{effect leleka_lost}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "2"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "2"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{tag_add smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{remove select}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{effect reset_manual_control}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lost2"}}
			}
		}
		{"service/leleka/back2"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "2"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "2"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 380}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "2"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_link}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "2"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{tag_remove smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "2"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
					}
					{add select}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/back2"}}
			}
		}
		{"service/leleka/goc2"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "2"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_cat}} {player {player "2"}}}
							{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/goc2"}}
			}
		}
		{"service/leleka/gos2"
			{autoreset}
			{condition
				{expression "1 & !2 & 3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "2"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "2"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "2"}}}
							{exclude {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/gos2"}}
			}
		}
		{"service/leleka/land2"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_cat}} {player {player "2"}}}
										{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "2"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_cat}} {player {player "2"}}}
									{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/land2"}}
			}
		}
		{"service/leleka/lands2"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "2"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "2"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "2"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "2"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lands2"}}
			}
		}
		{"service/leleka/none2"
			{autoreset}
			{condition
				{expression "1 & !2 & !3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "2"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "2"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/none2"}}
			}
		}
		{"service/leleka/orphan2"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "2"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
						}
					}
					{tag_add leleka_orphan}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/orphan2"}}
			}
		}
		{"service/leleka/adopt2"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag leleka_orphan}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "2"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_adopt}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "2"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{tag_remove leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/adopt2"}}
			}
		}
		{"service/leleka/lost3"
			{autoreset}
			{condition
				{expression "2 & !1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "3"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "3"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
								{mode farthest}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "3"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 400}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "3"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "3"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "3"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{effect leleka_lost}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "3"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "3"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{tag_add smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{remove select}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{effect reset_manual_control}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lost3"}}
			}
		}
		{"service/leleka/back3"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "3"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "3"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 380}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "3"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_link}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "3"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{tag_remove smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "3"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
					}
					{add select}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/back3"}}
			}
		}
		{"service/leleka/goc3"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "3"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_cat}} {player {player "3"}}}
							{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/goc3"}}
			}
		}
		{"service/leleka/gos3"
			{autoreset}
			{condition
				{expression "1 & !2 & 3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "3"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "3"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "3"}}}
							{exclude {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/gos3"}}
			}
		}
		{"service/leleka/land3"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_cat}} {player {player "3"}}}
										{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "3"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_cat}} {player {player "3"}}}
									{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/land3"}}
			}
		}
		{"service/leleka/lands3"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "3"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "3"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "3"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "3"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lands3"}}
			}
		}
		{"service/leleka/none3"
			{autoreset}
			{condition
				{expression "1 & !2 & !3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "3"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "3"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/none3"}}
			}
		}
		{"service/leleka/orphan3"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "3"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
						}
					}
					{tag_add leleka_orphan}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/orphan3"}}
			}
		}
		{"service/leleka/adopt3"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag leleka_orphan}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "3"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_adopt}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "3"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{tag_remove leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/adopt3"}}
			}
		}
		{"service/leleka/lost4"
			{autoreset}
			{condition
				{expression "2 & !1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "4"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "4"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
								{mode farthest}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "4"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 400}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "4"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "4"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "4"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{effect leleka_lost}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "4"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "4"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{tag_add smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{remove select}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{effect reset_manual_control}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lost4"}}
			}
		}
		{"service/leleka/back4"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "4"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "4"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 380}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "4"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_link}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "4"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{tag_remove smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "4"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
					}
					{add select}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/back4"}}
			}
		}
		{"service/leleka/goc4"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "4"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_cat}} {player {player "4"}}}
							{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/goc4"}}
			}
		}
		{"service/leleka/gos4"
			{autoreset}
			{condition
				{expression "1 & !2 & 3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "4"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "4"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "4"}}}
							{exclude {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/gos4"}}
			}
		}
		{"service/leleka/land4"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_cat}} {player {player "4"}}}
										{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "4"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_cat}} {player {player "4"}}}
									{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/land4"}}
			}
		}
		{"service/leleka/lands4"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "4"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "4"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "4"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "4"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lands4"}}
			}
		}
		{"service/leleka/none4"
			{autoreset}
			{condition
				{expression "1 & !2 & !3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "4"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "4"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/none4"}}
			}
		}
		{"service/leleka/orphan4"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "4"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
						}
					}
					{tag_add leleka_orphan}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/orphan4"}}
			}
		}
		{"service/leleka/adopt4"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag leleka_orphan}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "4"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_adopt}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "4"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{tag_remove leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/adopt4"}}
			}
		}
		{"service/leleka/lost5"
			{autoreset}
			{condition
				{expression "2 & !1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "5"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "5"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
								{mode farthest}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "5"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 400}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "5"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "5"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "5"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{effect leleka_lost}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "5"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "5"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{tag_add smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{remove select}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{effect reset_manual_control}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lost5"}}
			}
		}
		{"service/leleka/back5"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "5"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "5"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 380}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "5"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_link}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "5"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{tag_remove smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "5"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
					}
					{add select}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/back5"}}
			}
		}
		{"service/leleka/goc5"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "5"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_cat}} {player {player "5"}}}
							{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/goc5"}}
			}
		}
		{"service/leleka/gos5"
			{autoreset}
			{condition
				{expression "1 & !2 & 3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "5"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "5"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "5"}}}
							{exclude {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/gos5"}}
			}
		}
		{"service/leleka/land5"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_cat}} {player {player "5"}}}
										{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "5"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_cat}} {player {player "5"}}}
									{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/land5"}}
			}
		}
		{"service/leleka/lands5"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "5"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "5"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "5"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "5"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lands5"}}
			}
		}
		{"service/leleka/none5"
			{autoreset}
			{condition
				{expression "1 & !2 & !3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "5"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "5"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/none5"}}
			}
		}
		{"service/leleka/orphan5"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "5"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
						}
					}
					{tag_add leleka_orphan}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/orphan5"}}
			}
		}
		{"service/leleka/adopt5"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag leleka_orphan}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "5"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_adopt}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "5"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{tag_remove leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/adopt5"}}
			}
		}
		{"service/leleka/lost6"
			{autoreset}
			{condition
				{expression "2 & !1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "6"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "6"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
								{mode farthest}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "6"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 400}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "6"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "6"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "6"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{effect leleka_lost}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "6"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "6"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{tag_add smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{remove select}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{effect reset_manual_control}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lost6"}}
			}
		}
		{"service/leleka/back6"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "6"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "6"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 380}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "6"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_link}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "6"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{tag_remove smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "6"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
					}
					{add select}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/back6"}}
			}
		}
		{"service/leleka/goc6"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "6"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_cat}} {player {player "6"}}}
							{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/goc6"}}
			}
		}
		{"service/leleka/gos6"
			{autoreset}
			{condition
				{expression "1 & !2 & 3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "6"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "6"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "6"}}}
							{exclude {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/gos6"}}
			}
		}
		{"service/leleka/land6"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_cat}} {player {player "6"}}}
										{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "6"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_cat}} {player {player "6"}}}
									{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/land6"}}
			}
		}
		{"service/leleka/lands6"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "6"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "6"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "6"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "6"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lands6"}}
			}
		}
		{"service/leleka/none6"
			{autoreset}
			{condition
				{expression "1 & !2 & !3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "6"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "6"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/none6"}}
			}
		}
		{"service/leleka/orphan6"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "6"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
						}
					}
					{tag_add leleka_orphan}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/orphan6"}}
			}
		}
		{"service/leleka/adopt6"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag leleka_orphan}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "6"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_adopt}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "6"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{tag_remove leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/adopt6"}}
			}
		}
		{"service/leleka/lost7"
			{autoreset}
			{condition
				{expression "2 & !1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "7"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "7"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
								{mode farthest}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "7"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 400}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "7"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "7"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "7"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{effect leleka_lost}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "7"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "7"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{tag_add smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{remove select}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{effect reset_manual_control}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lost7"}}
			}
		}
		{"service/leleka/back7"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "7"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "7"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 380}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "7"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_link}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "7"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{tag_remove smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "7"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
					}
					{add select}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/back7"}}
			}
		}
		{"service/leleka/goc7"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "7"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_cat}} {player {player "7"}}}
							{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/goc7"}}
			}
		}
		{"service/leleka/gos7"
			{autoreset}
			{condition
				{expression "1 & !2 & 3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "7"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "7"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "7"}}}
							{exclude {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/gos7"}}
			}
		}
		{"service/leleka/land7"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_cat}} {player {player "7"}}}
										{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "7"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_cat}} {player {player "7"}}}
									{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/land7"}}
			}
		}
		{"service/leleka/lands7"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "7"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "7"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "7"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "7"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lands7"}}
			}
		}
		{"service/leleka/none7"
			{autoreset}
			{condition
				{expression "1 & !2 & !3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "7"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "7"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/none7"}}
			}
		}
		{"service/leleka/orphan7"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "7"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
						}
					}
					{tag_add leleka_orphan}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/orphan7"}}
			}
		}
		{"service/leleka/adopt7"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag leleka_orphan}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "7"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_adopt}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "7"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{tag_remove leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/adopt7"}}
			}
		}
		{"service/leleka/lost8"
			{autoreset}
			{condition
				{expression "2 & !1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "8"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "8"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
								{mode farthest}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "8"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 400}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "8"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "8"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "8"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{effect leleka_lost}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "8"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "8"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{tag_add smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{remove select}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{effect reset_manual_control}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lost8"}}
			}
		}
		{"service/leleka/back8"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "8"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "8"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 380}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "8"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_link}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "8"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{tag_remove smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "8"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
					}
					{add select}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/back8"}}
			}
		}
		{"service/leleka/goc8"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "8"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_cat}} {player {player "8"}}}
							{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/goc8"}}
			}
		}
		{"service/leleka/gos8"
			{autoreset}
			{condition
				{expression "1 & !2 & 3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "8"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "8"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "8"}}}
							{exclude {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/gos8"}}
			}
		}
		{"service/leleka/land8"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_cat}} {player {player "8"}}}
										{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "8"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_cat}} {player {player "8"}}}
									{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/land8"}}
			}
		}
		{"service/leleka/lands8"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "8"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "8"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "8"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "8"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lands8"}}
			}
		}
		{"service/leleka/none8"
			{autoreset}
			{condition
				{expression "1 & !2 & !3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "8"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "8"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/none8"}}
			}
		}
		{"service/leleka/orphan8"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "8"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
						}
					}
					{tag_add leleka_orphan}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/orphan8"}}
			}
		}
		{"service/leleka/adopt8"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag leleka_orphan}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "8"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_adopt}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "8"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{tag_remove leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/adopt8"}}
			}
		}
		{"service/leleka/lost9"
			{autoreset}
			{condition
				{expression "2 & !1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "9"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "9"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
								{mode farthest}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "9"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 400}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "9"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "9"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "9"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{effect leleka_lost}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "9"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "9"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{tag_add smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{remove select}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{effect reset_manual_control}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lost9"}}
			}
		}
		{"service/leleka/back9"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "9"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "9"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 380}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "9"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_link}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "9"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{tag_remove smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "9"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
					}
					{add select}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/back9"}}
			}
		}
		{"service/leleka/goc9"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "9"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_cat}} {player {player "9"}}}
							{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/goc9"}}
			}
		}
		{"service/leleka/gos9"
			{autoreset}
			{condition
				{expression "1 & !2 & 3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "9"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "9"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "9"}}}
							{exclude {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/gos9"}}
			}
		}
		{"service/leleka/land9"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_cat}} {player {player "9"}}}
										{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "9"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_cat}} {player {player "9"}}}
									{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/land9"}}
			}
		}
		{"service/leleka/lands9"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "9"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "9"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "9"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "9"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lands9"}}
			}
		}
		{"service/leleka/none9"
			{autoreset}
			{condition
				{expression "1 & !2 & !3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "9"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "9"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/none9"}}
			}
		}
		{"service/leleka/orphan9"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "9"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
						}
					}
					{tag_add leleka_orphan}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/orphan9"}}
			}
		}
		{"service/leleka/adopt9"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag leleka_orphan}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "9"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_adopt}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "9"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{tag_remove leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/adopt9"}}
			}
		}
		{"service/leleka/lost10"
			{autoreset}
			{condition
				{expression "2 & !1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "10"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "10"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
								{mode farthest}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "10"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 400}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "10"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "10"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "10"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{effect leleka_lost}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "10"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "10"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{tag_add smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{remove select}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{effect reset_manual_control}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lost10"}}
			}
		}
		{"service/leleka/back10"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "10"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "10"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 380}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "10"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_link}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "10"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{tag_remove smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "10"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
					}
					{add select}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/back10"}}
			}
		}
		{"service/leleka/goc10"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "10"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_cat}} {player {player "10"}}}
							{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/goc10"}}
			}
		}
		{"service/leleka/gos10"
			{autoreset}
			{condition
				{expression "1 & !2 & 3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "10"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "10"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "10"}}}
							{exclude {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/gos10"}}
			}
		}
		{"service/leleka/land10"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_cat}} {player {player "10"}}}
										{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "10"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_cat}} {player {player "10"}}}
									{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/land10"}}
			}
		}
		{"service/leleka/lands10"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "10"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "10"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "10"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "10"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lands10"}}
			}
		}
		{"service/leleka/none10"
			{autoreset}
			{condition
				{expression "1 & !2 & !3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "10"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "10"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/none10"}}
			}
		}
		{"service/leleka/orphan10"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "10"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
						}
					}
					{tag_add leleka_orphan}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/orphan10"}}
			}
		}
		{"service/leleka/adopt10"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag leleka_orphan}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "10"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_adopt}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "10"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{tag_remove leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/adopt10"}}
			}
		}
		{"service/leleka/lost11"
			{autoreset}
			{condition
				{expression "2 & !1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "11"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "11"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
								{mode farthest}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "11"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 400}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "11"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "11"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "11"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{effect leleka_lost}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "11"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "11"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{tag_add smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{remove select}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{effect reset_manual_control}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lost11"}}
			}
		}
		{"service/leleka/back11"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "11"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "11"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 380}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "11"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_link}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "11"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{tag_remove smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "11"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
					}
					{add select}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/back11"}}
			}
		}
		{"service/leleka/goc11"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "11"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_cat}} {player {player "11"}}}
							{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/goc11"}}
			}
		}
		{"service/leleka/gos11"
			{autoreset}
			{condition
				{expression "1 & !2 & 3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "11"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "11"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "11"}}}
							{exclude {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/gos11"}}
			}
		}
		{"service/leleka/land11"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_cat}} {player {player "11"}}}
										{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "11"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_cat}} {player {player "11"}}}
									{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/land11"}}
			}
		}
		{"service/leleka/lands11"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "11"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "11"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "11"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "11"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lands11"}}
			}
		}
		{"service/leleka/none11"
			{autoreset}
			{condition
				{expression "1 & !2 & !3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "11"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "11"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/none11"}}
			}
		}
		{"service/leleka/orphan11"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "11"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
						}
					}
					{tag_add leleka_orphan}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/orphan11"}}
			}
		}
		{"service/leleka/adopt11"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag leleka_orphan}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "11"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_adopt}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "11"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{tag_remove leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/adopt11"}}
			}
		}
		{"service/leleka/lost12"
			{autoreset}
			{condition
				{expression "2 & !1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "12"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "12"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
								{mode farthest}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "12"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 400}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "12"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "12"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "12"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{effect leleka_lost}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "12"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "12"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{tag_add smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{remove select}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{effect reset_manual_control}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lost12"}}
			}
		}
		{"service/leleka/back12"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "12"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "12"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 380}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "12"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_link}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "12"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{tag_remove smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "12"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
					}
					{add select}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/back12"}}
			}
		}
		{"service/leleka/goc12"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "12"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_cat}} {player {player "12"}}}
							{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/goc12"}}
			}
		}
		{"service/leleka/gos12"
			{autoreset}
			{condition
				{expression "1 & !2 & 3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "12"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "12"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "12"}}}
							{exclude {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/gos12"}}
			}
		}
		{"service/leleka/land12"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_cat}} {player {player "12"}}}
										{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "12"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_cat}} {player {player "12"}}}
									{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/land12"}}
			}
		}
		{"service/leleka/lands12"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "12"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "12"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "12"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "12"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lands12"}}
			}
		}
		{"service/leleka/none12"
			{autoreset}
			{condition
				{expression "1 & !2 & !3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "12"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "12"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/none12"}}
			}
		}
		{"service/leleka/orphan12"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "12"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
						}
					}
					{tag_add leleka_orphan}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/orphan12"}}
			}
		}
		{"service/leleka/adopt12"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag leleka_orphan}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "12"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_adopt}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "12"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{tag_remove leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/adopt12"}}
			}
		}
		{"service/leleka/lost13"
			{autoreset}
			{condition
				{expression "2 & !1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "13"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "13"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
								{mode farthest}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "13"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 400}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "13"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "13"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "13"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{effect leleka_lost}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "13"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "13"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{tag_add smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{remove select}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{effect reset_manual_control}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lost13"}}
			}
		}
		{"service/leleka/back13"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "13"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "13"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 380}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "13"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_link}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "13"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{tag_remove smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "13"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
					}
					{add select}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/back13"}}
			}
		}
		{"service/leleka/goc13"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "13"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_cat}} {player {player "13"}}}
							{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/goc13"}}
			}
		}
		{"service/leleka/gos13"
			{autoreset}
			{condition
				{expression "1 & !2 & 3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "13"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "13"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "13"}}}
							{exclude {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/gos13"}}
			}
		}
		{"service/leleka/land13"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_cat}} {player {player "13"}}}
										{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "13"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_cat}} {player {player "13"}}}
									{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/land13"}}
			}
		}
		{"service/leleka/lands13"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "13"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "13"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "13"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "13"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lands13"}}
			}
		}
		{"service/leleka/none13"
			{autoreset}
			{condition
				{expression "1 & !2 & !3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "13"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "13"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/none13"}}
			}
		}
		{"service/leleka/orphan13"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "13"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
						}
					}
					{tag_add leleka_orphan}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/orphan13"}}
			}
		}
		{"service/leleka/adopt13"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag leleka_orphan}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "13"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_adopt}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "13"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{tag_remove leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/adopt13"}}
			}
		}
		{"service/leleka/lost14"
			{autoreset}
			{condition
				{expression "2 & !1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "14"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "14"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
								{mode farthest}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "14"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 400}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "14"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "14"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "14"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{effect leleka_lost}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "14"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "14"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{tag_add smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{remove select}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{effect reset_manual_control}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lost14"}}
			}
		}
		{"service/leleka/back14"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "14"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "14"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 380}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "14"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_link}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "14"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{tag_remove smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "14"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
					}
					{add select}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/back14"}}
			}
		}
		{"service/leleka/goc14"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "14"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_cat}} {player {player "14"}}}
							{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/goc14"}}
			}
		}
		{"service/leleka/gos14"
			{autoreset}
			{condition
				{expression "1 & !2 & 3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "14"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "14"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "14"}}}
							{exclude {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/gos14"}}
			}
		}
		{"service/leleka/land14"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_cat}} {player {player "14"}}}
										{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "14"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_cat}} {player {player "14"}}}
									{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/land14"}}
			}
		}
		{"service/leleka/lands14"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "14"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "14"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "14"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "14"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lands14"}}
			}
		}
		{"service/leleka/none14"
			{autoreset}
			{condition
				{expression "1 & !2 & !3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "14"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "14"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/none14"}}
			}
		}
		{"service/leleka/orphan14"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "14"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
						}
					}
					{tag_add leleka_orphan}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/orphan14"}}
			}
		}
		{"service/leleka/adopt14"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag leleka_orphan}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "14"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_adopt}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "14"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{tag_remove leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/adopt14"}}
			}
		}
		{"service/leleka/lost15"
			{autoreset}
			{condition
				{expression "2 & !1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "15"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "15"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
								{mode farthest}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "15"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 400}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "15"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "15"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "15"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{effect leleka_lost}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "15"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "15"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{tag_add smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{remove select}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{effect reset_manual_control}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lost15"}}
			}
		}
		{"service/leleka/back15"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "15"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "15"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 380}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "15"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_link}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "15"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{tag_remove smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "15"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
					}
					{add select}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/back15"}}
			}
		}
		{"service/leleka/goc15"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "15"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_cat}} {player {player "15"}}}
							{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/goc15"}}
			}
		}
		{"service/leleka/gos15"
			{autoreset}
			{condition
				{expression "1 & !2 & 3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "15"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "15"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "15"}}}
							{exclude {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/gos15"}}
			}
		}
		{"service/leleka/land15"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_cat}} {player {player "15"}}}
										{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "15"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_cat}} {player {player "15"}}}
									{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/land15"}}
			}
		}
		{"service/leleka/lands15"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "15"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "15"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "15"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "15"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lands15"}}
			}
		}
		{"service/leleka/none15"
			{autoreset}
			{condition
				{expression "1 & !2 & !3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "15"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "15"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/none15"}}
			}
		}
		{"service/leleka/orphan15"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "15"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
						}
					}
					{tag_add leleka_orphan}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/orphan15"}}
			}
		}
		{"service/leleka/adopt15"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag leleka_orphan}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "15"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_adopt}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "15"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{tag_remove leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/adopt15"}}
			}
		}
		{"service/leleka/lost16"
			{autoreset}
			{condition
				{expression "2 & !1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "16"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "16"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
								{mode farthest}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "16"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 400}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "16"}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "16"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "16"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{effect leleka_lost}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "16"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "16"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
							{mode farthest}
						}
						{amount 1}
					}
					{tag_add smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{remove select}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
					}
					{effect reset_manual_control}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lost16"}}
			}
		}
		{"service/leleka/back16"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "16"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "16"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 380}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "16"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_link}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag uav_jammed}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "16"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{tag_remove smalluav_no_connect}
				}
				{"ables"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "16"}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag smalluav_no_connect}} {tag {tag leleka_done}}}
						}
					}
					{add select}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/back16"}}
			}
		}
		{"service/leleka/goc16"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "16"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_cat}} {player {player "16"}}}
							{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/goc16"}}
			}
		}
		{"service/leleka/gos16"
			{autoreset}
			{condition
				{expression "1 & !2 & 3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag leleka_go}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "16"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "16"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"action"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag leleka_go}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{drop orders}
					{action move}
					{target
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "16"}}}
							{exclude {state {state inactive}} {tag {tag hidden}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag leleka_go}}}
									{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
								}
							}
						}
						{amount 1}
					}
				}
				{"delay" {time 3}}
				{"trigger" {name "service/leleka/gos16"}}
			}
		}
		{"service/leleka/land16"
			{autoreset}
			{condition
				{expression "1"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_cat}} {player {player "16"}}}
										{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "16"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_cat}} {player {player "16"}}}
									{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/land16"}}
			}
		}
		{"service/leleka/lands16"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.near"
						{units
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
							{sort
								{type entity}
								{entity
									{source advanced}
									{ignore_captured_by_user 0}
									{group
										{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "16"}}}
										{exclude {state {state inactive}} {tag {tag hidden}}}
									}
								}
							}
							{amount 1}
						}
						{near_to
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "16"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
						{distance 60}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "16"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
						{sort
							{type entity}
							{entity
								{source advanced}
								{ignore_captured_by_user 0}
								{group
									{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "16"}}}
									{exclude {state {state inactive}} {tag {tag hidden}}}
								}
							}
						}
						{amount 1}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/lands16"}}
			}
		}
		{"service/leleka/none16"
			{autoreset}
			{condition
				{expression "1 & !2 & !3"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag leleka_rtb}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_cat}} {player {player "16"}}}
								{exclude {tag {tag destroyed}} {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
					{"3.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "16"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag leleka_rtb}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_chute}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/none16"}}
			}
		}
		{"service/leleka/orphan16"
			{autoreset}
			{condition
				{expression "1 & !2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag smalluav_no_connect}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "16"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag smalluav_no_connect}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_orphan}} {tag {tag leleka_done}}}
						}
					}
					{tag_add leleka_orphan}
				}
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/orphan16"}}
			}
		}
		{"service/leleka/adopt16"
			{autoreset}
			{condition
				{expression "1 & 2"}
				{terms
					{"1.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag leleka_orphan}}}
								{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
							}
						}
					}
					{"2.entities"
						{selector
							{source advanced}
							{ignore_captured_by_user 0}
							{group
								{include {prop {prop leleka_gcs}} {state {state "operatable inhabited"}} {player {player "16"}}}
								{exclude {state {state inactive}} {tag {tag hidden}}}
							}
						}
					}
				}
			}
			{actions
				{"effect"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{effect leleka_adopt}
				}
				{"entity_state"
					{selector
						{source advanced}
						{ignore_captured_by_user 0}
						{group
							{include {prop {prop leleka_uav}} {player {player "16"}} {tag {tag leleka_orphan}}}
							{exclude {tag {tag destroyed}} {tag {tag ally}} {state {state inactive}} {tag {tag leleka_done}}}
						}
					}
					{tag_remove leleka_orphan}
				}
				{"delay" {time 0.5}}
				{"trigger" {name "service/leleka/adopt16"}}
			}
		}
;LELEKA END
		(include "/map/nso_fpv_pickup.inc")
	}
}
