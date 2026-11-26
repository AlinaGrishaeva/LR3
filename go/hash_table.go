package structures

type hashEntry struct {
	key, value string
	used       bool
}
type HashTable struct{ linear, double []hashEntry }

func NewHashTable(size int) *HashTable {
	if size < 5 {
		size = 101
	}
	return &HashTable{linear: make([]hashEntry, size), double: make([]hashEntry, size)}
}
func hashString(key string, mod int, multiplier uint32) int {
	var sum uint32
	for i := 0; i < len(key); i++ {
		sum = sum*multiplier + uint32(key[i])
	}
	return int(sum % uint32(mod))
}
func (h *HashTable) InsertLinear(key, value string) {
	if len(h.linear) == 0 {
		*h = *NewHashTable(101)
	}
	start := hashString(key, len(h.linear), 31)
	for i := 0; i < len(h.linear); i++ {
		index := (start + i) % len(h.linear)
		if !h.linear[index].used || h.linear[index].key == key {
			h.linear[index] = hashEntry{key: key, value: value, used: true}
			return
		}
	}
}
func (h *HashTable) FindLinear(key string) (string, bool) {
	if len(h.linear) == 0 {
		return "", false
	}
	start := hashString(key, len(h.linear), 31)
	for i := 0; i < len(h.linear); i++ {
		entry := h.linear[(start+i)%len(h.linear)]
		if !entry.used {
			return "", false
		}
		if entry.key == key {
			return entry.value, true
		}
	}
	return "", false
}
func (h *HashTable) InsertDouble(key, value string) {
	if len(h.double) == 0 {
		*h = *NewHashTable(101)
	}
	size := len(h.double)
	start := hashString(key, size, 31)
	step := 1 + hashString(key, size-1, 17)
	for i := 0; i < size; i++ {
		index := (start + i*step) % size
		if !h.double[index].used || h.double[index].key == key {
			h.double[index] = hashEntry{key: key, value: value, used: true}
			return
		}
	}
}
func (h *HashTable) FindDouble(key string) (string, bool) {
	if len(h.double) == 0 {
		return "", false
	}
	size := len(h.double)
	start := hashString(key, size, 31)
	step := 1 + hashString(key, size-1, 17)
	for i := 0; i < size; i++ {
		entry := h.double[(start+i*step)%size]
		if !entry.used {
			return "", false
		}
		if entry.key == key {
			return entry.value, true
		}
	}
	return "", false
}
func (h *HashTable) LinearEntries() map[string]string {
	result := make(map[string]string)
	for _, e := range h.linear {
		if e.used {
			result[e.key] = e.value
		}
	}
	return result
}
func (h *HashTable) DoubleEntries() map[string]string {
	result := make(map[string]string)
	for _, e := range h.double {
		if e.used {
			result[e.key] = e.value
		}
	}
	return result
}
func (h *HashTable) Clear() {
	for i := range h.linear {
		h.linear[i] = hashEntry{}
	}
	for i := range h.double {
		h.double[i] = hashEntry{}
	}
}
