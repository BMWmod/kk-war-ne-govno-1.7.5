; One station with an operator at it flies one drone. A thrown drone has the tag fpv_new, a Sting sting_new (custom3.inc); the nearest free manned station of its kind (prop drone_station, sting_station) of the same player within 100 m takes it,
; both get the tag fpv_pair<n>. Without such a station, or 5 s after the man has left it, the drone gets fpv_refused and falls as an item. The station is free again 3 s after its drone is gone.
; Range on every map: about 100 m around the manned station (115 m straight to the drone, which flies 40 .. 70 m high), 300 m ahead of a directional aerial (150 m around its point, prop fpv_beam), 250 m around an aerial of the Sting (tag fpv_aerial_up), for Sting drones only (prop sting_ukr); 4 s outside: the drone falls.
; Written by _build/carriers.py ; included by the second line of every match map.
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 5}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
				{"delay" {time 4}}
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
	}
}
