#include <benchmark/benchmark.h>

#include "Array.h"
#include "DoublyList.h"
#include "FullTree.h"
#include "HashTable.h"
#include "Queue.h"
#include "SinglyList.h"
#include "Stack.h"

static void BM_ArrayPush(benchmark::State &state)
{
    for (auto _ : state)
    {
        ArrayData array;
        for (int i = 0; i < state.range(0); i++)
            array.pushBack("x");
    }
}
BENCHMARK(BM_ArrayPush)->Arg(100)->Arg(1000);

static void BM_SinglyPush(benchmark::State &state)
{
    for (auto _ : state)
    {
        SSpisok list;
        for (int i = 0; i < state.range(0); i++)
            list.pushBack("x");
    }
}
BENCHMARK(BM_SinglyPush)->Arg(100)->Arg(1000);

static void BM_DoublyPush(benchmark::State &state)
{
    for (auto _ : state)
    {
        DSpisok list;
        for (int i = 0; i < state.range(0); i++)
            list.pushBack("x");
    }
}
BENCHMARK(BM_DoublyPush)->Arg(100)->Arg(1000);

static void BM_QueuePushPop(benchmark::State &state)
{
    QueueData queue;
    std::string value;
    for (auto _ : state)
    {
        queue.push("x");
        queue.pop(value);
    }
}
BENCHMARK(BM_QueuePushPop);

static void BM_StackPushPop(benchmark::State &state)
{
    StackData stack;
    std::string value;
    for (auto _ : state)
    {
        stack.push("x");
        stack.pop(value);
    }
}
BENCHMARK(BM_StackPushPop);

static void BM_HashGet(benchmark::State &state)
{
    HashTable table;
    for (int i = 0; i < state.range(0); i++)
        table.put(std::to_string(i), "x");

    std::string value;
    for (auto _ : state)
        benchmark::DoNotOptimize(table.get("50", value));
}
BENCHMARK(BM_HashGet)->Arg(100)->Arg(1000);

static void BM_TreeSearch(benchmark::State &state)
{
    FullTree tree;
    for (int i = 0; i < state.range(0); i++)
        tree.insert(std::to_string(i));

    for (auto _ : state)
        benchmark::DoNotOptimize(tree.contains("missing"));
}
BENCHMARK(BM_TreeSearch)->Arg(100)->Arg(1000);

BENCHMARK_MAIN();
