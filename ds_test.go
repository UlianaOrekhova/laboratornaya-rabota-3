package ds

import (
	"os"
	"path/filepath"
	"strconv"
	"testing"

	"github.com/stretchr/testify/assert"
	"github.com/stretchr/testify/require"
)

func TestArray(t *testing.T) {
	a := &ArrayData{}
	a.PushBack("c")
	assert.True(t, a.InsertAt(0, "a"))
	assert.True(t, a.InsertAt(1, "b"))
	assert.False(t, a.InsertAt(-1, "x"))
	assert.False(t, a.InsertAt(10, "x"))

	value, ok := a.GetAt(1)
	assert.True(t, ok)
	assert.Equal(t, "b", value)
	_, ok = a.GetAt(3)
	assert.False(t, ok)

	assert.True(t, a.SetAt(0, "z"))
	assert.False(t, a.SetAt(3, "z"))
	assert.True(t, a.EraseAt(0))
	assert.False(t, a.EraseAt(5))
	assert.Equal(t, 2, a.Length())
}

func TestSinglyList(t *testing.T) {
	s := &SSpisok{}
	s.PushFront("b")
	s.PushFront("a")
	assert.True(t, s.InsertAfter("b", "d"))
	assert.True(t, s.InsertAfter("b", "c"))
	assert.False(t, s.InsertAfter("zz", "x"))
	assert.Equal(t, []string{"a", "b", "c", "d"}, s.Items())

	assert.True(t, s.EraseValue("a"))
	assert.True(t, s.EraseValue("c"))
	assert.True(t, s.EraseValue("d"))
	assert.False(t, s.EraseValue("zz"))
	s.PushBack("e")
	assert.Equal(t, []string{"b", "e"}, s.Items())
	assert.True(t, s.Contains("e"))
	assert.False(t, s.Contains("a"))
	assert.Equal(t, 2, s.Length())
}

func TestDoublyList(t *testing.T) {
	d := &DSpisok{}
	d.PushFront("b")
	d.PushBack("d")
	assert.True(t, d.InsertBefore("b", "a"))
	assert.True(t, d.InsertBefore("d", "c"))
	assert.False(t, d.InsertBefore("zz", "x"))
	assert.Equal(t, []string{"a", "b", "c", "d"}, d.Items())
	assert.Equal(t, []string{"d", "c", "b", "a"}, d.Reversed())

	assert.True(t, d.EraseValue("a"))
	assert.True(t, d.EraseValue("d"))
	assert.False(t, d.EraseValue("zz"))
	assert.True(t, d.Contains("b"))
	assert.Equal(t, 2, d.Length())

	empty := &DSpisok{}
	empty.PushFront("a")
	assert.Equal(t, []string{"a"}, empty.Reversed())
}

func TestQueueAndStack(t *testing.T) {
	q := &QueueData{}
	s := &StackData{}
	assert.True(t, q.Empty())
	assert.True(t, s.Empty())
	_, ok := q.Pop()
	assert.False(t, ok)
	_, ok = s.Pop()
	assert.False(t, ok)

	for _, v := range []string{"1", "2"} {
		q.Push(v)
		s.Push(v)
	}
	first, _ := q.Pop()
	last, _ := s.Pop()
	assert.Equal(t, "1", first)
	assert.Equal(t, "2", last)
}

func TestHashTable(t *testing.T) {
	h := &HashTable{}
	for i := 0; i < 500; i++ {
		h.Put("key"+strconv.Itoa(i), "old")
		h.Put("key"+strconv.Itoa(i), strconv.Itoa(i))
	}
	assert.Equal(t, 500, h.Length())
	for i := 0; i < 500; i++ {
		value, ok := h.Get("key" + strconv.Itoa(i))
		require.True(t, ok)
		assert.Equal(t, strconv.Itoa(i), value)
		assert.True(t, h.Remove("key"+strconv.Itoa(i)))
	}
	_, ok := h.Get("key1")
	assert.False(t, ok)
	assert.False(t, h.Remove("key1"))
}

func TestFullTree(t *testing.T) {
	tree := &FullTree{}
	assert.True(t, tree.IsFull())
	tree.Insert("1")
	tree.Insert("2")
	assert.False(t, tree.IsFull())
	tree.Insert("3")
	tree.Insert("4")
	tree.Insert("5")
	assert.True(t, tree.IsFull())
	assert.True(t, tree.Contains("5"))
	assert.True(t, tree.Remove("2"))
	assert.False(t, tree.Remove("100"))
	assert.Equal(t, "1 3 4 5", Format(tree))
}

func TestSerialization(t *testing.T) {
	dir := t.TempDir()
	text := filepath.Join(dir, "data.txt")
	bin := filepath.Join(dir, "data.bin")

	all := []Container{&ArrayData{}, &SSpisok{}, &DSpisok{}, &QueueData{}, &StackData{}, &HashTable{}, &FullTree{}}
	for _, c := range all {
		c.SetItems([]string{"key", "hello world"})
		require.NoError(t, SaveText(c, text))
		require.NoError(t, SaveBinary(c, bin))

		c.SetItems(nil)
		require.NoError(t, LoadText(c, text))
		assert.Equal(t, []string{"key", "hello world"}, c.Items())

		c.SetItems(nil)
		require.NoError(t, LoadBinary(c, bin))
		assert.Equal(t, []string{"key", "hello world"}, c.Items())
	}
}

func TestBadFiles(t *testing.T) {
	name := filepath.Join(t.TempDir(), "bad")
	a := &ArrayData{}
	a.PushBack("keep")

	assert.Error(t, LoadText(a, name))
	assert.Error(t, LoadBinary(a, name))

	for _, data := range []string{"", "abc\n", "-1\n", "5\nonly one\n"} {
		require.NoError(t, os.WriteFile(name, []byte(data), 0o600))
		assert.Error(t, LoadText(a, name))
	}
	for _, data := range []string{"", "\x01\x00\x00\x00", "\x01\x00\x00\x00\xff\xff\xff\xff", "\x01\x00\x00\x00\x0a\x00\x00\x00abc"} {
		require.NoError(t, os.WriteFile(name, []byte(data), 0o600))
		assert.Error(t, LoadBinary(a, name))
	}

	assert.Equal(t, []string{"keep"}, a.Items())
}
