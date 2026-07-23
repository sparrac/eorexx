#!/usr/bin/env rexx

args = .SysCArgs

sum = 0
N   = args~items

do i = 1 to N
  sum += args[i]
end

if N <> 0 then
  say sum/N

exit
