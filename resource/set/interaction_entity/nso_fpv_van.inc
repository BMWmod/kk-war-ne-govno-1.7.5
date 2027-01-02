; A van uses the same FPV pair ids, timeout and range checks as portable
; stations. Each occupied console gives one channel. The driver gives none.
{
    "nso_fpv_van"
    {on spawn
        {call "nso_van_off"}
        {delay 0.3 {call "nso_van_update"}}
    }
    {on crew in {delay 0.2 {call "nso_van_update"}}}
    {on crew out {delay 0.1 {call "nso_van_update"}}}
    {on operatable on {delay 0.2 {call "nso_van_update"}}}
    {on operatable off {call "nso_van_off"}}
    {on repair {delay 0.2 {call "nso_van_update"}}}
    {on "mp_destroy" {call "nso_van_off"}}
    {on "nso_van_off"
        {tags add "fpv_busy"}
        {with_linked_entity "beam" {auto_operatable 0}}
    }

    ; Build a fresh count from the authoritative pair tags after crew changes
    ; and assignment. There is no global counter or polling on parked vans.
    {on "nso_van_count"
        {tags remove "nso_in_use1"}
        {tags remove "nso_in_use2"}
        {tags remove "nso_in_use3"}
        {tags remove "nso_in_use4"}
        {if tagged "fpv_pair1" {call "nso_van_take"}}
        {if tagged "fpv_pair2" {call "nso_van_take"}}
        {if tagged "fpv_pair3" {call "nso_van_take"}}
        {if tagged "fpv_pair4" {call "nso_van_take"}}
        {if tagged "fpv_pair5" {call "nso_van_take"}}
        {if tagged "fpv_pair6" {call "nso_van_take"}}
        {if tagged "fpv_pair7" {call "nso_van_take"}}
        {if tagged "fpv_pair8" {call "nso_van_take"}}
        {if tagged "fpv_pair9" {call "nso_van_take"}}
        {if tagged "fpv_pair10" {call "nso_van_take"}}
        {if tagged "fpv_pair11" {call "nso_van_take"}}
        {if tagged "fpv_pair12" {call "nso_van_take"}}
        {if tagged "fpv_pair13" {call "nso_van_take"}}
        {if tagged "fpv_pair14" {call "nso_van_take"}}
        {if tagged "fpv_pair15" {call "nso_van_take"}}
        {if tagged "fpv_pair16" {call "nso_van_take"}}
        {if tagged "fpv_pair17" {call "nso_van_take"}}
        {if tagged "fpv_pair18" {call "nso_van_take"}}
        {if tagged "fpv_pair19" {call "nso_van_take"}}
        {if tagged "fpv_pair20" {call "nso_van_take"}}
        {if tagged "fpv_pair21" {call "nso_van_take"}}
        {if tagged "fpv_pair22" {call "nso_van_take"}}
        {if tagged "fpv_pair23" {call "nso_van_take"}}
        {if tagged "fpv_pair24" {call "nso_van_take"}}
    }
    {on "nso_van_take"
        {if not tagged "nso_in_use1" {tags add "nso_in_use1"}
         else not tagged "nso_in_use2" {tags add "nso_in_use2"}
         else not tagged "nso_in_use3" {tags add "nso_in_use3"}
         else {tags add "nso_in_use4"}}
    }
    {on "nso_van_update"
        {call "nso_van_count"}
        {call "nso_van_refresh"}
    }
    ; The release event is sent after the three-second wait, immediately
    ; before the map removes this pair id. Discount just that one pair.
    {on "nso_van_release"
        {call "nso_van_count"}
        {call "nso_van_subtract"}
        {call "nso_van_refresh"}
    }
    {on "nso_van_subtract"
        {if tagged "nso_in_use4" {tags remove "nso_in_use4"}
         else tagged "nso_in_use3" {tags remove "nso_in_use3"}
         else tagged "nso_in_use2" {tags remove "nso_in_use2"}
         else tagged "nso_in_use1" {tags remove "nso_in_use1"}
         else {tags remove "fpv_busy"}}
    }
    {on "nso_van_console"
        {tags add "nso_manned"}
        {call "nso_van_subtract"}
    }
    {on "nso_van_refresh"
        {if dead {call "nso_van_off"}
         else tagged "destroyed" {call "nso_van_off"}
         else not operatable {call "nso_van_off"}
         else
            {tags add "fpv_busy"}
            {tags remove "nso_manned"}
            {if crew_in_place "commander" {call "nso_van_console"}}
            {if crew_in_place "seat1" {call "nso_van_console"}}
            {if crew_in_place "seat2" {call "nso_van_console"}}
            {if crew_in_place "seat3" {call "nso_van_console"}}
            {if tagged "nso_manned"
                {with_linked_entity "beam" {auto_operatable 1}}
             else {call "nso_van_off"}}
        }
    }
}
