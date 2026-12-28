; One station with an operator at it flies one FPV drone. A thrown drone has the tag fpv_new (custom3.inc); the nearest free manned station (prop drone_station) of the same player within 150 m takes it,
; both get the tag fpv_pair<n>. Without such a station, or 5 s after the man has left it, the drone gets fpv_refused and falls as an item. The station is free again 3 s after its drone is gone.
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
							{distance 150}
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
							{distance 150}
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
							{distance 150}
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
							{distance 150}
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
							{distance 150}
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
							{distance 150}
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
							{distance 150}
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
							{distance 150}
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
							{distance 150}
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
							{distance 150}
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
							{distance 150}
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
							{distance 150}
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
							{distance 150}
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
							{distance 150}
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
							{distance 150}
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
							{distance 150}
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
							{distance 150}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
								{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
							{include {prop {prop drone_station}}}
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
								{include {prop {prop drone_station}} {state {state operatable}}}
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
									{include {prop {prop drone_station}} {state {state operatable}}}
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
	}
}
