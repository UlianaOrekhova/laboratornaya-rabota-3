package ds

import (
	"strconv"
	"testing"
)

func BenchmarkArrayPush(b *testing.B) {
	a := &ArrayData{}
	for i := 0; i < b.N; i++ {
		a.PushBack("x")
	}
}

func BenchmarkSinglyPush(b *testing.B) {
	s := &SSpisok{}
	for i := 0; i < b.N; i++ {
		s.PushBack("x")
	}
}

func BenchmarkDoublyPush(b *testing.B) {
	d := &DSpisok{}
	for i := 0; i < b.N; i++ {
		d.PushBack("x")
	}
}

func BenchmarkQueuePushPop(b *testing.B) {
	q := &QueueData{}
	for i := 0; i < b.N; i++ {
		q.Push("x")
		q.Pop()
	}
}

func BenchmarkStackPushPop(b *testing.B) {
	s := &StackData{}
	for i := 0; i < b.N; i++ {
		s.Push("x")
		s.Pop()
	}
}

func BenchmarkHashGet(b *testing.B) {
	h := &HashTable{}
	for i := 0; i < 1000; i++ {
		h.Put(strconv.Itoa(i), "x")
	}
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		h.Get("50")
	}
}

func BenchmarkTreeSearch(b *testing.B) {
	tree := &FullTree{}
	for i := 0; i < 1000; i++ {
		tree.Insert(strconv.Itoa(i))
	}
	b.ResetTimer()
	for i := 0; i < b.N; i++ {
		tree.Contains("missing")
	}
}
