{Helpers
    {triggers
        {"service/irn/winter"
            {autoreset}
            {condition
                {terms
                    {"1.entities"
                        {selector
                            {ignore_captured_by_user 0}
                            {tag irn_paint_pending}
                        }
                    }
                }
            }
            {actions
                {"entity_state"
                    {selector
                        {ignore_captured_by_user 0}
                        {tag irn_paint_pending}
                    }
                    {tag_add irn_snow}
                    {tag_remove irn_paint_pending}
                }
            }
        }
    }
}
