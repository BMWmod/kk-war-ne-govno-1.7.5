{
    "irn_air_collision"
    {on contact overload
        {if effector "tree" {call "irn_obstacle_hit"}
         else effector "construction"
            {if contact_velocity 15 {call "irn_obstacle_hit"}
             else {inherited}}
         else {inherited}}
    }
    {on "irn_obstacle_hit"
        {if not tagged "irn_crashed"
            {if not tagged "destroyed"
                {tags add "irn_crashed"}
                {chassis_work 0}
                {components "engine" break}
                {call "mp_destroy"}
            }
        }
    }
}
