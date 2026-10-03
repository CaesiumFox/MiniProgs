project('clicalculator', 'cpp', default_options: ['cpp_std=c++23'])

cxxopts_dep = dependency('cxxopts')
gtest_dep = dependency('gtest')
gmock_dep = dependency('gmock')
    thread_dep = dependency('threads')

srcs = []
main_srcs = []
test_srcs = []

subdir('src')
subdir('test')

calc_lib = static_library(
    'calc',
    srcs
)

executable(
    'calc',
    main_srcs,
    link_with: calc_lib,
    dependencies: [
        cxxopts_dep
    ],
)

calc_gtest = executable(
    'calc_gtest',
    test_srcs,
    include_directories: 'src',
    dependencies: [
        gtest_dep,
        gmock_dep,
        thread_dep
    ],
    link_with: calc_lib
)

test(
    'gtest_all_tests',
    calc_gtest,
    protocol: 'gtest',
    timeout: -1
)
