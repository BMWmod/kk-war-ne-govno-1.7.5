;AGM-45 Shrike of the Kilshon: only the radars its own seeker sees (the launcher and the other units know of more), the one nearest to its line of flight first
{selector
	{type "kilshon_seeker"}
	{group
		{ignore {invisible}}
		{sort time_to_aim}
	}
}
