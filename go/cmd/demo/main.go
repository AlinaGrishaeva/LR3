package main

import (
	"fmt"
	"log"

	"lr3go"
)

func main() {
	array := &structures.Array{}
	array.Push("Apple")
	array.Push("Banana")

	list := &structures.SinglyList{}
	list.PushTail("One")
	list.PushTail("Two")

	queue := &structures.Queue{}
	queue.Push("First")
	queue.Push("Second")

	stack := &structures.Stack{}
	stack.Push("Bottom")
	stack.Push("Top")

	hash := structures.NewHashTable(101)
	hash.InsertLinear("name", "Alice")
	hash.InsertDouble("city", "Tomsk")

	tree := &structures.AVLTree{}
	tree.Insert("Pear")
	tree.Insert("Apple")
	tree.Insert("Orange")

	fmt.Println("Array:", array.Values())
	fmt.Println("SinglyList:", list.Values())
	fmt.Println("Queue:", queue.Values())
	fmt.Println("Stack (top first):", stack.Values())
	fmt.Println("AVLTree:", tree.Values())
	fmt.Println("HashTable:", hash.LinearEntries(), hash.DoubleEntries())

	if err := structures.SaveText("array.json", array); err != nil {
		log.Fatal(err)
	}
	restored := &structures.Array{}
	if err := structures.LoadText("array.json", restored); err != nil {
		log.Fatal(err)
	}
	fmt.Println("Restored array:", restored.Values())
}
