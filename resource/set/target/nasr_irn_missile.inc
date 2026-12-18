(define "nasr_irn_selector"
{selector
    {type "nasr_irn_%x"}
    {group
        {sort {in_range 5000} {class proj_nasr_irn_gps_%x}}
        {ignore {class proj_nasr_irn_gps_%a}}
    }
}
)
("nasr_irn_selector" x(00) a(01))
("nasr_irn_selector" x(01) a(00))
