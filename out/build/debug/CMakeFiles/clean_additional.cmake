# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "AnalyzeClient\\AnalyzeClient_autogen"
  "AnalyzeClient\\CMakeFiles\\AnalyzeClient_autogen.dir\\AutogenUsed.txt"
  "AnalyzeClient\\CMakeFiles\\AnalyzeClient_autogen.dir\\ParseCache.txt"
  )
endif()
