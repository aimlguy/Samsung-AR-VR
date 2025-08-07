cmake_minimum_required(VERSION 3.22.1)

# For the store overlay
project("storeoverlay")

add_library(store-native-lib SHARED
            stub.cpp)

find_library(log-lib log)
target_link_libraries(store-native-lib ${log-lib})
