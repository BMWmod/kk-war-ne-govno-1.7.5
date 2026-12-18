{
    "qaem_irn_release"
    {on fire "bomber" overload
        ("low_speed_bullet")
        ("cw_check_shooting" weap_id(bomber))
        {tags remove "launch_00"}
        {tags remove "launch_01"}
        {tags remove "launch_02"}
        {tags remove "launch_03"}
        {if name "00" {call "drop_00"}
         else name "01" {call "drop_01"}
         else tagged "next_bomber_right" {call "drop_01"}
         else {call "drop_00"}
        }
    }
    {on "drop_00"
        {tags add "next_bomber_right"}
        {tags add "launch_00"}
        {spawn "qaem_irn_guided_00" "release_00" x}
        {kill_delay "clear_launch_00"}
        {delay 2.0 "clear_launch_00" {tags remove "launch_00"}}
    }
    {on "drop_01"
        {tags remove "next_bomber_right"}
        {tags add "launch_01"}
        {spawn "qaem_irn_guided_01" "release_01" x}
        {kill_delay "clear_launch_01"}
        {delay 2.0 "clear_launch_01" {tags remove "launch_01"}}
    }
}
{
    "yasin_irn_release"
    {on fire "bomber" overload
        ("low_speed_bullet")
        ("cw_check_shooting" weap_id(bomber))
        {tags remove "launch_00"}
        {tags remove "launch_01"}
        {tags remove "launch_02"}
        {tags remove "launch_03"}
        {if name "00" {call "drop_00"}
         else name "01" {call "drop_01"}
         else tagged "next_bomber_right" {call "drop_01"}
         else {call "drop_00"}
        }
    }
    {on "drop_00"
        {tags add "next_bomber_right"}
        {tags add "launch_00"}
        {spawn "yasin_irn_guided_00" "release_00" x}
        {kill_delay "clear_launch_00"}
        {delay 2.0 "clear_launch_00" {tags remove "launch_00"}}
    }
    {on "drop_01"
        {tags remove "next_bomber_right"}
        {tags add "launch_01"}
        {spawn "yasin_irn_guided_01" "release_01" x}
        {kill_delay "clear_launch_01"}
        {delay 2.0 "clear_launch_01" {tags remove "launch_01"}}
    }
}
{
    "sadid_irn_release"
    {on fire "bomber" overload
        ("low_speed_bullet")
        ("cw_check_shooting" weap_id(bomber))
        {tags remove "launch_00"}
        {tags remove "launch_01"}
        {tags remove "launch_02"}
        {tags remove "launch_03"}
        {if name "00" {call "drop_00"}
         else name "01" {call "drop_01"}
         else tagged "next_bomber_right" {call "drop_01"}
         else {call "drop_00"}
        }
    }
    {on "drop_00"
        {tags add "next_bomber_right"}
        {tags add "launch_00"}
        {spawn "sadid_irn_guided_00" "release_00" x}
        {kill_delay "clear_launch_00"}
        {delay 2.0 "clear_launch_00" {tags remove "launch_00"}}
    }
    {on "drop_01"
        {tags remove "next_bomber_right"}
        {tags add "launch_01"}
        {spawn "sadid_irn_guided_01" "release_01" x}
        {kill_delay "clear_launch_01"}
        {delay 2.0 "clear_launch_01" {tags remove "launch_01"}}
    }
    {on fire "bomber1" overload
        ("low_speed_bullet")
        ("cw_check_shooting" weap_id(bomber1))
        {tags remove "launch_00"}
        {tags remove "launch_01"}
        {tags remove "launch_02"}
        {tags remove "launch_03"}
        {if name "00" {call "drop_02"}
         else name "01" {call "drop_03"}
         else tagged "next_bomber1_right" {call "drop_03"}
         else {call "drop_02"}
        }
    }
    {on "drop_02"
        {tags add "next_bomber1_right"}
        {tags add "launch_02"}
        {spawn "sadid_irn_guided_02" "release_02" x}
        {kill_delay "clear_launch_02"}
        {delay 2.0 "clear_launch_02" {tags remove "launch_02"}}
    }
    {on "drop_03"
        {tags remove "next_bomber1_right"}
        {tags add "launch_03"}
        {spawn "sadid_irn_guided_03" "release_03" x}
        {kill_delay "clear_launch_03"}
        {delay 2.0 "clear_launch_03" {tags remove "launch_03"}}
    }
}
