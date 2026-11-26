package structures

import (
	"os"
	"reflect"
	"testing"
)

func TestArray(t *testing.T) {
	var a Array
	a.Push("a")
	a.Push("b")
	if !a.Insert(1, "x") || !reflect.DeepEqual(a.Values(), []string{"a", "x", "b"}) {
		t.Fatal(a.Values())
	}
	if v, ok := a.Get(1); !ok || v != "x" {
		t.Fatal(v, ok)
	}
	if !a.Set(1, "y") || !a.Remove(0) || a.Remove(50) {
		t.Fatal(a.Values())
	}
	a.Clear()
	if len(a.Values()) != 0 {
		t.Fatal(a.Values())
	}
}
func TestSinglyList(t *testing.T) {
	var l SinglyList
	l.PushHead("b")
	l.PushHead("a")
	l.PushTail("c")
	if !l.Find("b") || l.Find("x") || !l.InsertAfter("b", "bb") || l.Remove("x") || !l.Remove("a") {
		t.Fatal(l.Values())
	}
	if !reflect.DeepEqual(l.Values(), []string{"b", "bb", "c"}) {
		t.Fatal(l.Values())
	}
	l.Clear()
}
func TestDoublyList(t *testing.T) {
	var l DoublyList
	l.PushHead("b")
	l.PushHead("a")
	l.PushTail("c")
	if !l.Find("b") || l.Find("x") || !l.Remove("b") || l.Remove("x") {
		t.Fatal(l.Values())
	}
	if !reflect.DeepEqual(l.Values(), []string{"a", "c"}) {
		t.Fatal(l.Values())
	}
	l.Clear()
}
func TestQueueAndStack(t *testing.T) {
	var q Queue
	if _, ok := q.Pop(); ok {
		t.Fatal("empty queue")
	}
	q.Push("a")
	q.Push("b")
	if v, ok := q.Pop(); !ok || v != "a" {
		t.Fatal(v, ok)
	}
	if !reflect.DeepEqual(q.Values(), []string{"b"}) {
		t.Fatal(q.Values())
	}
	q.Clear()
	var s Stack
	if _, ok := s.Pop(); ok {
		t.Fatal("empty stack")
	}
	s.Push("a")
	s.Push("b")
	if v, ok := s.Pop(); !ok || v != "b" {
		t.Fatal(v, ok)
	}
	if !reflect.DeepEqual(s.Values(), []string{"a"}) {
		t.Fatal(s.Values())
	}
	s.Clear()
}
func TestHashTable(t *testing.T) {
	h := NewHashTable(11)
	h.InsertLinear("a", "one")
	h.InsertLinear("a", "two")
	if v, ok := h.FindLinear("a"); !ok || v != "two" {
		t.Fatal(v, ok)
	}
	if _, ok := h.FindLinear("missing"); ok {
		t.Fatal("unexpected key")
	}
	h.InsertDouble("b", "three")
	if v, ok := h.FindDouble("b"); !ok || v != "three" {
		t.Fatal(v, ok)
	}
	if _, ok := h.FindDouble("missing"); ok {
		t.Fatal("unexpected key")
	}
}
func TestAVLTree(t *testing.T) {
	var tree AVLTree
	for _, v := range []string{"d", "b", "f", "a", "c", "e", "g"} {
		if !tree.Insert(v) {
			t.Fatal(v)
		}
	}
	if tree.Insert("d") || !tree.Find("c") || tree.Find("z") {
		t.Fatal(tree.Values())
	}
	if !reflect.DeepEqual(tree.Values(), []string{"a", "b", "c", "d", "e", "f", "g"}) {
		t.Fatal(tree.Values())
	}
	tree.Clear()
}
func TestTextSerialization(t *testing.T) {
	file := "test_data.json"
	defer os.Remove(file)
	source := NewHashTable(11)
	source.InsertLinear("key", "value")
	source.InsertDouble("second", "two")
	if err := SaveText(file, source); err != nil {
		t.Fatal(err)
	}
	destination := NewHashTable(11)
	destination.InsertLinear("old", "old")
	if err := LoadText(file, destination); err != nil {
		t.Fatal(err)
	}
	if v, ok := destination.FindLinear("key"); !ok || v != "value" {
		t.Fatal(v, ok)
	}
	if _, ok := destination.FindLinear("old"); ok {
		t.Fatal("old value remained")
	}
	if v, ok := destination.FindDouble("second"); !ok || v != "two" {
		t.Fatal(v, ok)
	}

	array := &Array{}
	array.Push("hello world")
	if err := SaveText(file, array); err != nil {
		t.Fatal(err)
	}
	restored := &Array{}
	if err := LoadText(file, restored); err != nil {
		t.Fatal(err)
	}
	if !reflect.DeepEqual(array.Values(), restored.Values()) {
		t.Fatal(restored.Values())
	}
	if err := LoadText(file, &SinglyList{}); err == nil {
		t.Fatal("expected type mismatch")
	}
}

func TestAVLRotations(t *testing.T) {
	for _, values := range [][]string{{"c", "b", "a"}, {"a", "b", "c"}, {"c", "a", "b"}, {"a", "c", "b"}} {
		var tree AVLTree
		for _, value := range values {
			tree.Insert(value)
		}
		if !reflect.DeepEqual(tree.Values(), []string{"a", "b", "c"}) {
			t.Fatal(values, tree.Values())
		}
	}
}
func TestTextSerializationAllStructures(t *testing.T) {
	file := "all_structures.json"
	defer os.Remove(file)

	var list SinglyList
	list.PushTail("one")
	if err := SaveText(file, &list); err != nil {
		t.Fatal(err)
	}
	var list2 SinglyList
	if err := LoadText(file, &list2); err != nil || !reflect.DeepEqual(list.Values(), list2.Values()) {
		t.Fatal(err, list2.Values())
	}

	var doubly DoublyList
	doubly.PushTail("two")
	if err := SaveText(file, &doubly); err != nil {
		t.Fatal(err)
	}
	var doubly2 DoublyList
	if err := LoadText(file, &doubly2); err != nil || !reflect.DeepEqual(doubly.Values(), doubly2.Values()) {
		t.Fatal(err, doubly2.Values())
	}

	var queue Queue
	queue.Push("three")
	if err := SaveText(file, &queue); err != nil {
		t.Fatal(err)
	}
	var queue2 Queue
	if err := LoadText(file, &queue2); err != nil || !reflect.DeepEqual(queue.Values(), queue2.Values()) {
		t.Fatal(err, queue2.Values())
	}

	var stack Stack
	stack.Push("bottom")
	stack.Push("top")
	if err := SaveText(file, &stack); err != nil {
		t.Fatal(err)
	}
	var stack2 Stack
	if err := LoadText(file, &stack2); err != nil || !reflect.DeepEqual(stack.Values(), stack2.Values()) {
		t.Fatal(err, stack2.Values())
	}

	var tree AVLTree
	tree.Insert("four")
	if err := SaveText(file, &tree); err != nil {
		t.Fatal(err)
	}
	var tree2 AVLTree
	if err := LoadText(file, &tree2); err != nil || !reflect.DeepEqual(tree.Values(), tree2.Values()) {
		t.Fatal(err, tree2.Values())
	}

	var array Array
	if err := SaveText(file, &array); err != nil {
		t.Fatal(err)
	}
}
func TestTextSerializationErrors(t *testing.T) {
	file := "broken.json"
	defer os.Remove(file)
	if err := SaveText(file, 123); err == nil {
		t.Fatal("expected unsupported type error")
	}
	if err := os.WriteFile(file, []byte("{"), 0644); err != nil {
		t.Fatal(err)
	}
	var array Array
	if err := LoadText(file, &array); err == nil {
		t.Fatal("expected invalid JSON error")
	}
	if err := LoadText("file_that_does_not_exist.json", &array); err == nil {
		t.Fatal("expected file error")
	}
	if err := LoadText(file, 123); err == nil {
		t.Fatal("expected unsupported destination error")
	}
}
