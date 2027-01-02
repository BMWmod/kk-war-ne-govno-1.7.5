; Included inside fpv_operators.inc's triggers. Match the same 0..16 player
; slots as service/fpv_operator/assign. One launch at a time per player:
; let the usual FPV assignment consume fpv_new before handling the next
; pickup. A 10 m margin inside its 100 m link covers the initial climb.
; No launcher spends ammunition during an ordinary link check. If a
; channel disappears between a shot and this check, refund that shot only.
{"service/nso_fpv/link0"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "0"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group {select {tag {tag fpv_new}}}
                    {include {prop {prop smalluav_fpv}} {player {player "0"}}}
                }
            }}
        }
    }
    {actions
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "0"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
                {amount 1}
            }
            {tag_add nso_fpv_cur0}
        }
        {"switch"
            {"case"
                {condition {type near}
                    {units {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur0}}}}
                    }
                    {near_to {source advanced} {ignore_captured_by_user 0}
                        {group {include {prop {prop drone_station}} {state {state operatable}} {player {player "0"}}}
                            {exclude {tag {tag fpv_busy}} {tag {tag destroyed}} {state {state inactive}}}
                        }
                    }
                    {distance 90}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur0}}}}}
                    {effect nso_fpv_open}
                }
            }
            {"default"
                {"inventory"
                    {selector {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur0}}} {include {tag {tag nso_fpv_pending}}}}
                    }
                    {action add} {item "nso_fpv_round" "ammo"}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur0}}}}}
                    {effect nso_fpv_closed}
                }
            }
        }
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur0}}}}}
            {tag_add nso_fpv_seen}
            {tag_remove nso_fpv_cur0}
        }
        {"delay" {time 0.05}}
        {"trigger" {name "service/nso_fpv/link0"}}
    }
}
{"service/nso_fpv/round0"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "0"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "0"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
        }
    }
    {actions
        {"delay" {time 0.25}}
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "0"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }
            {tag_remove nso_fpv_seen}
        }
        {"trigger" {name "service/nso_fpv/round0"}}
    }
}
{"service/nso_fpv/link1"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "1"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group {select {tag {tag fpv_new}}}
                    {include {prop {prop smalluav_fpv}} {player {player "1"}}}
                }
            }}
        }
    }
    {actions
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "1"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
                {amount 1}
            }
            {tag_add nso_fpv_cur1}
        }
        {"switch"
            {"case"
                {condition {type near}
                    {units {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur1}}}}
                    }
                    {near_to {source advanced} {ignore_captured_by_user 0}
                        {group {include {prop {prop drone_station}} {state {state operatable}} {player {player "1"}}}
                            {exclude {tag {tag fpv_busy}} {tag {tag destroyed}} {state {state inactive}}}
                        }
                    }
                    {distance 90}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur1}}}}}
                    {effect nso_fpv_open}
                }
            }
            {"default"
                {"inventory"
                    {selector {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur1}}} {include {tag {tag nso_fpv_pending}}}}
                    }
                    {action add} {item "nso_fpv_round" "ammo"}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur1}}}}}
                    {effect nso_fpv_closed}
                }
            }
        }
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur1}}}}}
            {tag_add nso_fpv_seen}
            {tag_remove nso_fpv_cur1}
        }
        {"delay" {time 0.05}}
        {"trigger" {name "service/nso_fpv/link1"}}
    }
}
{"service/nso_fpv/round1"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "1"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "1"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
        }
    }
    {actions
        {"delay" {time 0.25}}
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "1"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }
            {tag_remove nso_fpv_seen}
        }
        {"trigger" {name "service/nso_fpv/round1"}}
    }
}
{"service/nso_fpv/link2"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "2"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group {select {tag {tag fpv_new}}}
                    {include {prop {prop smalluav_fpv}} {player {player "2"}}}
                }
            }}
        }
    }
    {actions
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "2"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
                {amount 1}
            }
            {tag_add nso_fpv_cur2}
        }
        {"switch"
            {"case"
                {condition {type near}
                    {units {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur2}}}}
                    }
                    {near_to {source advanced} {ignore_captured_by_user 0}
                        {group {include {prop {prop drone_station}} {state {state operatable}} {player {player "2"}}}
                            {exclude {tag {tag fpv_busy}} {tag {tag destroyed}} {state {state inactive}}}
                        }
                    }
                    {distance 90}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur2}}}}}
                    {effect nso_fpv_open}
                }
            }
            {"default"
                {"inventory"
                    {selector {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur2}}} {include {tag {tag nso_fpv_pending}}}}
                    }
                    {action add} {item "nso_fpv_round" "ammo"}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur2}}}}}
                    {effect nso_fpv_closed}
                }
            }
        }
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur2}}}}}
            {tag_add nso_fpv_seen}
            {tag_remove nso_fpv_cur2}
        }
        {"delay" {time 0.05}}
        {"trigger" {name "service/nso_fpv/link2"}}
    }
}
{"service/nso_fpv/round2"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "2"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "2"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
        }
    }
    {actions
        {"delay" {time 0.25}}
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "2"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }
            {tag_remove nso_fpv_seen}
        }
        {"trigger" {name "service/nso_fpv/round2"}}
    }
}
{"service/nso_fpv/link3"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "3"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group {select {tag {tag fpv_new}}}
                    {include {prop {prop smalluav_fpv}} {player {player "3"}}}
                }
            }}
        }
    }
    {actions
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "3"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
                {amount 1}
            }
            {tag_add nso_fpv_cur3}
        }
        {"switch"
            {"case"
                {condition {type near}
                    {units {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur3}}}}
                    }
                    {near_to {source advanced} {ignore_captured_by_user 0}
                        {group {include {prop {prop drone_station}} {state {state operatable}} {player {player "3"}}}
                            {exclude {tag {tag fpv_busy}} {tag {tag destroyed}} {state {state inactive}}}
                        }
                    }
                    {distance 90}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur3}}}}}
                    {effect nso_fpv_open}
                }
            }
            {"default"
                {"inventory"
                    {selector {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur3}}} {include {tag {tag nso_fpv_pending}}}}
                    }
                    {action add} {item "nso_fpv_round" "ammo"}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur3}}}}}
                    {effect nso_fpv_closed}
                }
            }
        }
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur3}}}}}
            {tag_add nso_fpv_seen}
            {tag_remove nso_fpv_cur3}
        }
        {"delay" {time 0.05}}
        {"trigger" {name "service/nso_fpv/link3"}}
    }
}
{"service/nso_fpv/round3"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "3"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "3"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
        }
    }
    {actions
        {"delay" {time 0.25}}
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "3"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }
            {tag_remove nso_fpv_seen}
        }
        {"trigger" {name "service/nso_fpv/round3"}}
    }
}
{"service/nso_fpv/link4"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "4"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group {select {tag {tag fpv_new}}}
                    {include {prop {prop smalluav_fpv}} {player {player "4"}}}
                }
            }}
        }
    }
    {actions
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "4"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
                {amount 1}
            }
            {tag_add nso_fpv_cur4}
        }
        {"switch"
            {"case"
                {condition {type near}
                    {units {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur4}}}}
                    }
                    {near_to {source advanced} {ignore_captured_by_user 0}
                        {group {include {prop {prop drone_station}} {state {state operatable}} {player {player "4"}}}
                            {exclude {tag {tag fpv_busy}} {tag {tag destroyed}} {state {state inactive}}}
                        }
                    }
                    {distance 90}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur4}}}}}
                    {effect nso_fpv_open}
                }
            }
            {"default"
                {"inventory"
                    {selector {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur4}}} {include {tag {tag nso_fpv_pending}}}}
                    }
                    {action add} {item "nso_fpv_round" "ammo"}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur4}}}}}
                    {effect nso_fpv_closed}
                }
            }
        }
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur4}}}}}
            {tag_add nso_fpv_seen}
            {tag_remove nso_fpv_cur4}
        }
        {"delay" {time 0.05}}
        {"trigger" {name "service/nso_fpv/link4"}}
    }
}
{"service/nso_fpv/round4"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "4"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "4"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
        }
    }
    {actions
        {"delay" {time 0.25}}
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "4"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }
            {tag_remove nso_fpv_seen}
        }
        {"trigger" {name "service/nso_fpv/round4"}}
    }
}
{"service/nso_fpv/link5"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "5"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group {select {tag {tag fpv_new}}}
                    {include {prop {prop smalluav_fpv}} {player {player "5"}}}
                }
            }}
        }
    }
    {actions
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "5"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
                {amount 1}
            }
            {tag_add nso_fpv_cur5}
        }
        {"switch"
            {"case"
                {condition {type near}
                    {units {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur5}}}}
                    }
                    {near_to {source advanced} {ignore_captured_by_user 0}
                        {group {include {prop {prop drone_station}} {state {state operatable}} {player {player "5"}}}
                            {exclude {tag {tag fpv_busy}} {tag {tag destroyed}} {state {state inactive}}}
                        }
                    }
                    {distance 90}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur5}}}}}
                    {effect nso_fpv_open}
                }
            }
            {"default"
                {"inventory"
                    {selector {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur5}}} {include {tag {tag nso_fpv_pending}}}}
                    }
                    {action add} {item "nso_fpv_round" "ammo"}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur5}}}}}
                    {effect nso_fpv_closed}
                }
            }
        }
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur5}}}}}
            {tag_add nso_fpv_seen}
            {tag_remove nso_fpv_cur5}
        }
        {"delay" {time 0.05}}
        {"trigger" {name "service/nso_fpv/link5"}}
    }
}
{"service/nso_fpv/round5"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "5"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "5"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
        }
    }
    {actions
        {"delay" {time 0.25}}
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "5"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }
            {tag_remove nso_fpv_seen}
        }
        {"trigger" {name "service/nso_fpv/round5"}}
    }
}
{"service/nso_fpv/link6"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "6"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group {select {tag {tag fpv_new}}}
                    {include {prop {prop smalluav_fpv}} {player {player "6"}}}
                }
            }}
        }
    }
    {actions
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "6"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
                {amount 1}
            }
            {tag_add nso_fpv_cur6}
        }
        {"switch"
            {"case"
                {condition {type near}
                    {units {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur6}}}}
                    }
                    {near_to {source advanced} {ignore_captured_by_user 0}
                        {group {include {prop {prop drone_station}} {state {state operatable}} {player {player "6"}}}
                            {exclude {tag {tag fpv_busy}} {tag {tag destroyed}} {state {state inactive}}}
                        }
                    }
                    {distance 90}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur6}}}}}
                    {effect nso_fpv_open}
                }
            }
            {"default"
                {"inventory"
                    {selector {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur6}}} {include {tag {tag nso_fpv_pending}}}}
                    }
                    {action add} {item "nso_fpv_round" "ammo"}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur6}}}}}
                    {effect nso_fpv_closed}
                }
            }
        }
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur6}}}}}
            {tag_add nso_fpv_seen}
            {tag_remove nso_fpv_cur6}
        }
        {"delay" {time 0.05}}
        {"trigger" {name "service/nso_fpv/link6"}}
    }
}
{"service/nso_fpv/round6"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "6"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "6"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
        }
    }
    {actions
        {"delay" {time 0.25}}
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "6"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }
            {tag_remove nso_fpv_seen}
        }
        {"trigger" {name "service/nso_fpv/round6"}}
    }
}
{"service/nso_fpv/link7"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "7"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group {select {tag {tag fpv_new}}}
                    {include {prop {prop smalluav_fpv}} {player {player "7"}}}
                }
            }}
        }
    }
    {actions
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "7"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
                {amount 1}
            }
            {tag_add nso_fpv_cur7}
        }
        {"switch"
            {"case"
                {condition {type near}
                    {units {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur7}}}}
                    }
                    {near_to {source advanced} {ignore_captured_by_user 0}
                        {group {include {prop {prop drone_station}} {state {state operatable}} {player {player "7"}}}
                            {exclude {tag {tag fpv_busy}} {tag {tag destroyed}} {state {state inactive}}}
                        }
                    }
                    {distance 90}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur7}}}}}
                    {effect nso_fpv_open}
                }
            }
            {"default"
                {"inventory"
                    {selector {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur7}}} {include {tag {tag nso_fpv_pending}}}}
                    }
                    {action add} {item "nso_fpv_round" "ammo"}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur7}}}}}
                    {effect nso_fpv_closed}
                }
            }
        }
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur7}}}}}
            {tag_add nso_fpv_seen}
            {tag_remove nso_fpv_cur7}
        }
        {"delay" {time 0.05}}
        {"trigger" {name "service/nso_fpv/link7"}}
    }
}
{"service/nso_fpv/round7"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "7"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "7"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
        }
    }
    {actions
        {"delay" {time 0.25}}
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "7"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }
            {tag_remove nso_fpv_seen}
        }
        {"trigger" {name "service/nso_fpv/round7"}}
    }
}
{"service/nso_fpv/link8"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "8"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group {select {tag {tag fpv_new}}}
                    {include {prop {prop smalluav_fpv}} {player {player "8"}}}
                }
            }}
        }
    }
    {actions
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "8"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
                {amount 1}
            }
            {tag_add nso_fpv_cur8}
        }
        {"switch"
            {"case"
                {condition {type near}
                    {units {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur8}}}}
                    }
                    {near_to {source advanced} {ignore_captured_by_user 0}
                        {group {include {prop {prop drone_station}} {state {state operatable}} {player {player "8"}}}
                            {exclude {tag {tag fpv_busy}} {tag {tag destroyed}} {state {state inactive}}}
                        }
                    }
                    {distance 90}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur8}}}}}
                    {effect nso_fpv_open}
                }
            }
            {"default"
                {"inventory"
                    {selector {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur8}}} {include {tag {tag nso_fpv_pending}}}}
                    }
                    {action add} {item "nso_fpv_round" "ammo"}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur8}}}}}
                    {effect nso_fpv_closed}
                }
            }
        }
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur8}}}}}
            {tag_add nso_fpv_seen}
            {tag_remove nso_fpv_cur8}
        }
        {"delay" {time 0.05}}
        {"trigger" {name "service/nso_fpv/link8"}}
    }
}
{"service/nso_fpv/round8"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "8"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "8"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
        }
    }
    {actions
        {"delay" {time 0.25}}
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "8"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }
            {tag_remove nso_fpv_seen}
        }
        {"trigger" {name "service/nso_fpv/round8"}}
    }
}
{"service/nso_fpv/link9"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "9"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group {select {tag {tag fpv_new}}}
                    {include {prop {prop smalluav_fpv}} {player {player "9"}}}
                }
            }}
        }
    }
    {actions
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "9"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
                {amount 1}
            }
            {tag_add nso_fpv_cur9}
        }
        {"switch"
            {"case"
                {condition {type near}
                    {units {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur9}}}}
                    }
                    {near_to {source advanced} {ignore_captured_by_user 0}
                        {group {include {prop {prop drone_station}} {state {state operatable}} {player {player "9"}}}
                            {exclude {tag {tag fpv_busy}} {tag {tag destroyed}} {state {state inactive}}}
                        }
                    }
                    {distance 90}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur9}}}}}
                    {effect nso_fpv_open}
                }
            }
            {"default"
                {"inventory"
                    {selector {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur9}}} {include {tag {tag nso_fpv_pending}}}}
                    }
                    {action add} {item "nso_fpv_round" "ammo"}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur9}}}}}
                    {effect nso_fpv_closed}
                }
            }
        }
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur9}}}}}
            {tag_add nso_fpv_seen}
            {tag_remove nso_fpv_cur9}
        }
        {"delay" {time 0.05}}
        {"trigger" {name "service/nso_fpv/link9"}}
    }
}
{"service/nso_fpv/round9"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "9"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "9"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
        }
    }
    {actions
        {"delay" {time 0.25}}
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "9"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }
            {tag_remove nso_fpv_seen}
        }
        {"trigger" {name "service/nso_fpv/round9"}}
    }
}
{"service/nso_fpv/link10"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "10"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group {select {tag {tag fpv_new}}}
                    {include {prop {prop smalluav_fpv}} {player {player "10"}}}
                }
            }}
        }
    }
    {actions
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "10"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
                {amount 1}
            }
            {tag_add nso_fpv_cur10}
        }
        {"switch"
            {"case"
                {condition {type near}
                    {units {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur10}}}}
                    }
                    {near_to {source advanced} {ignore_captured_by_user 0}
                        {group {include {prop {prop drone_station}} {state {state operatable}} {player {player "10"}}}
                            {exclude {tag {tag fpv_busy}} {tag {tag destroyed}} {state {state inactive}}}
                        }
                    }
                    {distance 90}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur10}}}}}
                    {effect nso_fpv_open}
                }
            }
            {"default"
                {"inventory"
                    {selector {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur10}}} {include {tag {tag nso_fpv_pending}}}}
                    }
                    {action add} {item "nso_fpv_round" "ammo"}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur10}}}}}
                    {effect nso_fpv_closed}
                }
            }
        }
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur10}}}}}
            {tag_add nso_fpv_seen}
            {tag_remove nso_fpv_cur10}
        }
        {"delay" {time 0.05}}
        {"trigger" {name "service/nso_fpv/link10"}}
    }
}
{"service/nso_fpv/round10"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "10"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "10"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
        }
    }
    {actions
        {"delay" {time 0.25}}
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "10"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }
            {tag_remove nso_fpv_seen}
        }
        {"trigger" {name "service/nso_fpv/round10"}}
    }
}
{"service/nso_fpv/link11"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "11"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group {select {tag {tag fpv_new}}}
                    {include {prop {prop smalluav_fpv}} {player {player "11"}}}
                }
            }}
        }
    }
    {actions
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "11"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
                {amount 1}
            }
            {tag_add nso_fpv_cur11}
        }
        {"switch"
            {"case"
                {condition {type near}
                    {units {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur11}}}}
                    }
                    {near_to {source advanced} {ignore_captured_by_user 0}
                        {group {include {prop {prop drone_station}} {state {state operatable}} {player {player "11"}}}
                            {exclude {tag {tag fpv_busy}} {tag {tag destroyed}} {state {state inactive}}}
                        }
                    }
                    {distance 90}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur11}}}}}
                    {effect nso_fpv_open}
                }
            }
            {"default"
                {"inventory"
                    {selector {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur11}}} {include {tag {tag nso_fpv_pending}}}}
                    }
                    {action add} {item "nso_fpv_round" "ammo"}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur11}}}}}
                    {effect nso_fpv_closed}
                }
            }
        }
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur11}}}}}
            {tag_add nso_fpv_seen}
            {tag_remove nso_fpv_cur11}
        }
        {"delay" {time 0.05}}
        {"trigger" {name "service/nso_fpv/link11"}}
    }
}
{"service/nso_fpv/round11"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "11"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "11"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
        }
    }
    {actions
        {"delay" {time 0.25}}
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "11"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }
            {tag_remove nso_fpv_seen}
        }
        {"trigger" {name "service/nso_fpv/round11"}}
    }
}
{"service/nso_fpv/link12"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "12"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group {select {tag {tag fpv_new}}}
                    {include {prop {prop smalluav_fpv}} {player {player "12"}}}
                }
            }}
        }
    }
    {actions
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "12"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
                {amount 1}
            }
            {tag_add nso_fpv_cur12}
        }
        {"switch"
            {"case"
                {condition {type near}
                    {units {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur12}}}}
                    }
                    {near_to {source advanced} {ignore_captured_by_user 0}
                        {group {include {prop {prop drone_station}} {state {state operatable}} {player {player "12"}}}
                            {exclude {tag {tag fpv_busy}} {tag {tag destroyed}} {state {state inactive}}}
                        }
                    }
                    {distance 90}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur12}}}}}
                    {effect nso_fpv_open}
                }
            }
            {"default"
                {"inventory"
                    {selector {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur12}}} {include {tag {tag nso_fpv_pending}}}}
                    }
                    {action add} {item "nso_fpv_round" "ammo"}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur12}}}}}
                    {effect nso_fpv_closed}
                }
            }
        }
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur12}}}}}
            {tag_add nso_fpv_seen}
            {tag_remove nso_fpv_cur12}
        }
        {"delay" {time 0.05}}
        {"trigger" {name "service/nso_fpv/link12"}}
    }
}
{"service/nso_fpv/round12"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "12"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "12"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
        }
    }
    {actions
        {"delay" {time 0.25}}
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "12"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }
            {tag_remove nso_fpv_seen}
        }
        {"trigger" {name "service/nso_fpv/round12"}}
    }
}
{"service/nso_fpv/link13"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "13"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group {select {tag {tag fpv_new}}}
                    {include {prop {prop smalluav_fpv}} {player {player "13"}}}
                }
            }}
        }
    }
    {actions
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "13"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
                {amount 1}
            }
            {tag_add nso_fpv_cur13}
        }
        {"switch"
            {"case"
                {condition {type near}
                    {units {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur13}}}}
                    }
                    {near_to {source advanced} {ignore_captured_by_user 0}
                        {group {include {prop {prop drone_station}} {state {state operatable}} {player {player "13"}}}
                            {exclude {tag {tag fpv_busy}} {tag {tag destroyed}} {state {state inactive}}}
                        }
                    }
                    {distance 90}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur13}}}}}
                    {effect nso_fpv_open}
                }
            }
            {"default"
                {"inventory"
                    {selector {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur13}}} {include {tag {tag nso_fpv_pending}}}}
                    }
                    {action add} {item "nso_fpv_round" "ammo"}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur13}}}}}
                    {effect nso_fpv_closed}
                }
            }
        }
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur13}}}}}
            {tag_add nso_fpv_seen}
            {tag_remove nso_fpv_cur13}
        }
        {"delay" {time 0.05}}
        {"trigger" {name "service/nso_fpv/link13"}}
    }
}
{"service/nso_fpv/round13"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "13"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "13"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
        }
    }
    {actions
        {"delay" {time 0.25}}
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "13"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }
            {tag_remove nso_fpv_seen}
        }
        {"trigger" {name "service/nso_fpv/round13"}}
    }
}
{"service/nso_fpv/link14"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "14"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group {select {tag {tag fpv_new}}}
                    {include {prop {prop smalluav_fpv}} {player {player "14"}}}
                }
            }}
        }
    }
    {actions
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "14"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
                {amount 1}
            }
            {tag_add nso_fpv_cur14}
        }
        {"switch"
            {"case"
                {condition {type near}
                    {units {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur14}}}}
                    }
                    {near_to {source advanced} {ignore_captured_by_user 0}
                        {group {include {prop {prop drone_station}} {state {state operatable}} {player {player "14"}}}
                            {exclude {tag {tag fpv_busy}} {tag {tag destroyed}} {state {state inactive}}}
                        }
                    }
                    {distance 90}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur14}}}}}
                    {effect nso_fpv_open}
                }
            }
            {"default"
                {"inventory"
                    {selector {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur14}}} {include {tag {tag nso_fpv_pending}}}}
                    }
                    {action add} {item "nso_fpv_round" "ammo"}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur14}}}}}
                    {effect nso_fpv_closed}
                }
            }
        }
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur14}}}}}
            {tag_add nso_fpv_seen}
            {tag_remove nso_fpv_cur14}
        }
        {"delay" {time 0.05}}
        {"trigger" {name "service/nso_fpv/link14"}}
    }
}
{"service/nso_fpv/round14"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "14"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "14"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
        }
    }
    {actions
        {"delay" {time 0.25}}
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "14"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }
            {tag_remove nso_fpv_seen}
        }
        {"trigger" {name "service/nso_fpv/round14"}}
    }
}
{"service/nso_fpv/link15"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "15"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group {select {tag {tag fpv_new}}}
                    {include {prop {prop smalluav_fpv}} {player {player "15"}}}
                }
            }}
        }
    }
    {actions
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "15"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
                {amount 1}
            }
            {tag_add nso_fpv_cur15}
        }
        {"switch"
            {"case"
                {condition {type near}
                    {units {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur15}}}}
                    }
                    {near_to {source advanced} {ignore_captured_by_user 0}
                        {group {include {prop {prop drone_station}} {state {state operatable}} {player {player "15"}}}
                            {exclude {tag {tag fpv_busy}} {tag {tag destroyed}} {state {state inactive}}}
                        }
                    }
                    {distance 90}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur15}}}}}
                    {effect nso_fpv_open}
                }
            }
            {"default"
                {"inventory"
                    {selector {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur15}}} {include {tag {tag nso_fpv_pending}}}}
                    }
                    {action add} {item "nso_fpv_round" "ammo"}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur15}}}}}
                    {effect nso_fpv_closed}
                }
            }
        }
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur15}}}}}
            {tag_add nso_fpv_seen}
            {tag_remove nso_fpv_cur15}
        }
        {"delay" {time 0.05}}
        {"trigger" {name "service/nso_fpv/link15"}}
    }
}
{"service/nso_fpv/round15"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "15"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "15"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
        }
    }
    {actions
        {"delay" {time 0.25}}
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "15"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }
            {tag_remove nso_fpv_seen}
        }
        {"trigger" {name "service/nso_fpv/round15"}}
    }
}
{"service/nso_fpv/link16"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "16"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group {select {tag {tag fpv_new}}}
                    {include {prop {prop smalluav_fpv}} {player {player "16"}}}
                }
            }}
        }
    }
    {actions
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "16"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
                {amount 1}
            }
            {tag_add nso_fpv_cur16}
        }
        {"switch"
            {"case"
                {condition {type near}
                    {units {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur16}}}}
                    }
                    {near_to {source advanced} {ignore_captured_by_user 0}
                        {group {include {prop {prop drone_station}} {state {state operatable}} {player {player "16"}}}
                            {exclude {tag {tag fpv_busy}} {tag {tag destroyed}} {state {state inactive}}}
                        }
                    }
                    {distance 90}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur16}}}}}
                    {effect nso_fpv_open}
                }
            }
            {"default"
                {"inventory"
                    {selector {source advanced} {ignore_captured_by_user 0}
                        {group {select {tag {tag nso_fpv_cur16}}} {include {tag {tag nso_fpv_pending}}}}
                    }
                    {action add} {item "nso_fpv_round" "ammo"}
                }
                {"effect"
                    {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur16}}}}}
                    {effect nso_fpv_closed}
                }
            }
        }
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0} {group {select {tag {tag nso_fpv_cur16}}}}}
            {tag_add nso_fpv_seen}
            {tag_remove nso_fpv_cur16}
        }
        {"delay" {time 0.05}}
        {"trigger" {name "service/nso_fpv/link16"}}
    }
}
{"service/nso_fpv/round16"
    {autoreset}
    {condition {expression "1 & !2"}
        {terms
            {"1.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "16"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }}
            {"2.entities" {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "16"}}}
                    {exclude {tag {tag destroyed}} {tag {tag nso_fpv_seen}}}
                }
            }}
        }
    }
    {actions
        {"delay" {time 0.25}}
        {"entity_state"
            {selector {source advanced} {ignore_captured_by_user 0}
                {group
                    {include {prop {prop nso_fpv_pickup}} {player {player "16"}} {tag {tag nso_fpv_seen}}}
                    {exclude {tag {tag destroyed}}}
                }
            }
            {tag_remove nso_fpv_seen}
        }
        {"trigger" {name "service/nso_fpv/round16"}}
    }
}
