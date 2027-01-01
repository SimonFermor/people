<cfparam name="group_id" default="40">
<cfparam name="column_count" default="3">

<cfset column_counter = "">

<!--- Get group details --->
<cfset group = new people.functions.queries.groups().group(group_id)>
<cfset group_name = group.name[1]>

<h2><cfoutput>#group_name#</cfoutput></h2>

<!--- Get group people --->
<cfquery name="people" datasource="people">
  select g.mailing_label_name,
  p.id as people_id, p.first_name, p.middle_names, p.last_name, 
  ifnull(p.known_name, p.first_name) as known_name, p.by_line
  from people.group_people as g 
  inner join people.people as p
  on p.id = g.people_id
  where g.group_id = '#group_id#'
  and g.id >  596
  order by ifnull(p.known_name, p.first_name), last_name
</cfquery>

<div class="div_table">
<div class="div_table_body">

<!---<cfdump var="#people#">--->
<cfoutput>

<!-- Loop through each person -->
<cfloop query="people">

  <!--- Get the primary address for the person --->
  <cfquery name="address" datasource="people">
    select p.people_id, p.address_id,
      a.address_1, a.address_2, a.address_3, a.city,
      a.postal_code, c.title as country
    from addresses as p

    inner join addresses.addresses as a
    on p.address_id = a.id

    left outer join addresses.country_codes as c
    on c.id = a.country_id

    where p.people_id = #people.people_id#
      and p.deleted_at is null
      and p.is_primary = 1;
  </cfquery>

  <!--- Start a new row if the column counter equals the column count --->
  <cfif column_counter eq "#column_count#">
    </div>
    <div class="div_table_row">
  </cfif>

  <!--- Start / increment the column counter --->
  <cfif column_counter eq "">
    <div class="div_table_row">
    <cfset column_counter = "1">
  <cfelse>
    <cfif column_counter eq "#column_count#">
      <cfset column_counter = "1">
    <cfelse>
      <cfset column_counter = column_counter + 1>
    </cfif>
  </cfif>

  <div class="div_table_cell">
    <div>#people.mailing_label_name#</div>

    <div>
      <cfloop query="address">
        <div>#address.address_1#</div>
          <cfif address.address_2 neq ""><div>#address.address_2#</div></cfif>
          <cfif address.address_3 neq ""><div>#address.address_3#</div></cfif>
          <cfif address.city neq ""><div>#address.city#</div></cfif>
          <cfif address.postal_code neq ""><div>#address.postal_code#</div></cfif>
          <cfif address.country neq ""><div>#address.country#</div></cfif>
      </cfloop>
    </div>
  
    <div>
      people_id: #people.people_id#
    </div>
    
    <div>
      address_id: #address.address_id#
    </div>
  </div>

</cfloop>

</cfoutput>

</div>
</div>
</div>

<cfoutput>Group ID: #group_id#</cfoutput>

</body>

</html>
