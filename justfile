default:
    @just --lists

#compilers

cxx := "g++"
std := "-std=c++20"
inc := "-Iinclude"
warn := "-Wall -Wextra -Wpedantic"
build_dir := "build"

_prep:
    # any prep goes here :3

run: _prep
    {{ cxx }} main.cpp {{ std }} {{ inc }} {{ warn }} -O0 -g -o {{ build_dir }}/main
    ./{{ build_dir }}/main

test name: _prep
    {{ cxx }} tests/{{ name }}.cpp {{ std }} {{ warn }} {{ inc }} -O0 -o {{ build_dir }}/{{ name }}
    ./{{ build_dir }}/{{ name }}

test_all: _prep
    #!/usr/bin/env bash
    set -euo pipefail
    for file in tests/*.cpp; do
        name=$(basename "$file" .cpp)
        echo "running test $name"
        {{ cxx }} "$file" {{ std }} {{ warn }} {{ inc }} -O0 -o {{ build_dir }}/"$name"
        ./{{ build_dir }}/"$name"
    done
    echo "yay!! :D"

bench name: _prep
    {{ cxx }} performance/{{ name }}.cpp {{ std }} {{ inc }} {{ warn }} -O3 -o {{ build_dir }}/{{ name }}
    ./{{ build_dir }}/{{ name }}

clean:
    rm -rf {{ build_dir }}/*
