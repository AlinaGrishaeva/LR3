package structures

type doublyNode struct {
	value      string
	prev, next *doublyNode
}
type DoublyList struct{ head, tail *doublyNode }

func (l *DoublyList) PushHead(value string) {
	n := &doublyNode{value: value, next: l.head}
	if l.head != nil {
		l.head.prev = n
	} else {
		l.tail = n
	}
	l.head = n
}
func (l *DoublyList) PushTail(value string) {
	n := &doublyNode{value: value, prev: l.tail}
	if l.tail != nil {
		l.tail.next = n
	} else {
		l.head = n
	}
	l.tail = n
}
func (l *DoublyList) Find(value string) bool {
	for p := l.head; p != nil; p = p.next {
		if p.value == value {
			return true
		}
	}
	return false
}
func (l *DoublyList) Remove(value string) bool {
	for p := l.head; p != nil; p = p.next {
		if p.value == value {
			if p.prev != nil {
				p.prev.next = p.next
			} else {
				l.head = p.next
			}
			if p.next != nil {
				p.next.prev = p.prev
			} else {
				l.tail = p.prev
			}
			return true
		}
	}
	return false
}
func (l *DoublyList) Values() []string {
	var result []string
	for p := l.head; p != nil; p = p.next {
		result = append(result, p.value)
	}
	return result
}
func (l *DoublyList) Clear() { l.head, l.tail = nil, nil }
