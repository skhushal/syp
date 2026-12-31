Command :=
   ("-v"            | "--version"   )
  |("-h"            | "--help"      )
  |("-q"            | "--query"     )
  |("--db-check"    | "--db-rebuild")
  |($PackageCommand                 )
  |($GroupCommand                   )
  |($RepoCommand                    )
  |($QueryCommand                   )
  ;

$PackageCommand :=
  $Operator { $Operator }
  ;

$GroupCommand :=
   ("-G" | "--group")
  &($Operator { $Operator })
  ;

$RepoCommand :=
   ("-R" | "--repo")
  &($Operator { $Operator })
  ;

$Operator :=
   ("-l" | "--list"   )
  |("-s" | "--show"   )
  |("-i" | "--install")
  |("-r" | "--remove" )
  |("-u" | "--upgrade")
  |("-c" | "--check"  )
  ;

$QueryCommand :=
   ("-q"         | "--query")
  &($QueryString)
  ;

$QueryString := <QUOTED_STRING>
