//Isis Krystal Agramón Leal
//A00843802
#pragma once

template <typename T>
struct Edge {
    T source;
    T target;
    int weight;
    Edge() : source(), target(), weight(0) {}
    Edge(T source, T target, int weight) : source(source), target(target), weight(weight) {}
};