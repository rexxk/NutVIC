# NutVIC/tests

add_executable(cpu_tests
	adc_tests.cpp
	and_tests.cpp
	asl_tests.cpp
	bit_tests.cpp
	cmp_tests.cpp
	cpx_tests.cpp
	cpy_tests.cpp
	dec_tests.cpp
	dex_tests.cpp
	dey_tests.cpp
	eor_tests.cpp
	inc_tests.cpp
	inx_tests.cpp
	iny_tests.cpp
	lda_tests.cpp
	ldx_tests.cpp
	ldy_tests.cpp
	lsr_tests.cpp
	ora_tests.cpp
	rol_tests.cpp
	ror_tests.cpp
	sbc_tests.cpp
	sta_tests.cpp
	stx_tests.cpp
	sty_tests.cpp
)


target_sources(cpu_tests PRIVATE
	"${CMAKE_SOURCE_DIR}/src/chipset/PLA.cpp"
	"${CMAKE_SOURCE_DIR}/src/cpu/Cpu.cpp"
	"${CMAKE_SOURCE_DIR}/src/memory/Memory.cpp"
)

target_include_directories(cpu_tests PRIVATE ${CMAKE_SOURCE_DIR}/src ${imgui_SOURCE_DIR})
target_link_libraries(cpu_tests GTest::gtest_main)

set_property(TARGET cpu_tests PROPERTY CXX_STANDARD 26)

include(GoogleTest)
gtest_discover_tests(cpu_tests)
