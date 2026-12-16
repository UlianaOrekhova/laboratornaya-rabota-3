package main

import (
	"fmt"
	"log"

	"/home/orekhova/LR3/go/ds"
)

func show(name string, c ds.Container) {
	fmt.Printf("%s: %s\n", name, ds.Format(c))
}

func main() {
	array := &ds.ArrayData{}
	array.PushBack("10")
	array.PushBack("30")
	array.InsertAt(1, "20")

	singly := &ds.SSpisok{}
	singly.PushBack("b")
	singly.PushFront("a")
	singly.InsertAfter("b", "c")

	doubly := &ds.DSpisok{}
	doubly.PushBack("3")
	doubly.PushBack("7")
	doubly.InsertBefore("7", "5")

	queue := &ds.QueueData{}
	queue.Push("first")
	queue.Push("second")

	stack := &ds.StackData{}
	stack.Push("1")
	stack.Push("2")

	table := &ds.HashTable{}
	table.Put("name", "Ivan")
	table.Put("group", "SIB")

	tree := &ds.FullTree{}
	tree.Insert("8")
	tree.Insert("4")
	tree.Insert("12")

	show("Array", array)
	show("Singly list", singly)
	show("Doubly list", doubly)
	show("Queue", queue)
	show("Stack", stack)
	show("Hash table", table)
	show("Tree", tree)
	fmt.Println("Tree is full:", tree.IsFull())

	if err := ds.SaveText(array, "array.txt"); err != nil {
		log.Fatal(err)
	}
	if err := ds.SaveBinary(tree, "tree.bin"); err != nil {
		log.Fatal(err)
	}

	loadedArray := &ds.ArrayData{}
	loadedTree := &ds.FullTree{}
	if err := ds.LoadText(loadedArray, "array.txt"); err != nil {
		log.Fatal(err)
	}
	if err := ds.LoadBinary(loadedTree, "tree.bin"); err != nil {
		log.Fatal(err)
	}
	show("Loaded array", loadedArray)
	show("Loaded tree", loadedTree)
}
