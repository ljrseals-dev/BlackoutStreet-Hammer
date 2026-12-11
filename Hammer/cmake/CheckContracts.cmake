# Runs the exporter and compares its output with the committed contracts file.
execute_process(COMMAND ${EXPORTER} OUTPUT_FILE ${GENERATED} RESULT_VARIABLE rc)
if(NOT rc EQUAL 0)
    message(FATAL_ERROR "hammer_export_contracts failed (${rc})")
endif()
execute_process(COMMAND ${CMAKE_COMMAND} -E compare_files ${GENERATED} ${COMMITTED} RESULT_VARIABLE diff)
if(NOT diff EQUAL 0)
    message(FATAL_ERROR
        "contracts/blackout_contracts.json is out of date.\n"
        "Regenerate with: tools/export_contracts.sh   (or copy ${GENERATED})")
endif()
