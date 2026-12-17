add_subdirectory(Actor)
add_subdirectory(AutoPlacement)
add_subdirectory(Cooking)
add_subdirectory(Framework)
add_subdirectory(UI)

target_sources(uking PRIVATE
  gameItemUtils.cpp
  gameItemUtils.h
  gamePlayReport.cpp
  gamePlayReport.h
  ActorCaptureMgr.cpp
  ActorCaptureMgr.h
  ActorHeapUtil.cpp
  ActorHeapUtil.h
  CreatePlayerEquipActorMgr.cpp
  CreatePlayerEquipActorMgr.h
  DamageInfoMgr.cpp
  DamageInfoMgr.h
  E3Mgr.cpp
  E3Mgr.h
  gdtCommonFlags.cpp
  gdtCommonFlags.h
  gdtCommonFlagsAccessorDecls.inc
  gdtCommonFlagsAccessorDefs.inc
  gdtCommonFlagsHandleDecls.inc
  gdtCommonFlagsHandleDefs.inc
  NXArgs.cpp
  NXArgs.h
  OverlayArenaCoordinator.cpp
  OverlayArenaCoordinator.h
  ResidentActorMgr.cpp
  ResidentActorMgr.h
  SiteBossRematchMgr.cpp
  SiteBossRematchMgr.h
)

# gdtCommonFlags.cpp takes far longer to compile than any other file, so it has to start first.
# Ninja (1.12+) starts the longest dependency chains first: an extra step between the object and
# the link moves the object to the front of the build without changing its position in the link.
if (CMAKE_GENERATOR MATCHES "Ninja")
  set(slow_object "${CMAKE_BINARY_DIR}/CMakeFiles/uking.dir/src/Game/gdtCommonFlags.cpp${CMAKE_CXX_OUTPUT_EXTENSION}")
  set(slow_object_stamp "${CMAKE_CURRENT_BINARY_DIR}/gdtCommonFlags.stamp")
  add_custom_command(
    OUTPUT "${slow_object_stamp}"
    COMMAND "${CMAKE_COMMAND}" -E touch "${slow_object_stamp}"
    DEPENDS "${slow_object}"
    VERBATIM
  )
  add_custom_target(uking_compile_slow_object_first DEPENDS "${slow_object_stamp}")
  set_property(TARGET uking APPEND PROPERTY LINK_DEPENDS "${slow_object_stamp}")
endif()
