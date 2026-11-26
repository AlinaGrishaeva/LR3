package structures

import (
	"encoding/json"
	"errors"
	"os"
	"sort"
)

type textFile struct {
	Type   string            `json:"type"`
	Values []string          `json:"values,omitempty"`
	Linear map[string]string `json:"linear,omitempty"`
	Double map[string]string `json:"double,omitempty"`
}

// SaveText writes a structure to a readable JSON text file.
func SaveText(file string, data any) error {
	result := textFile{}
	switch value := data.(type) {
	case *Array:
		result.Type, result.Values = "array", value.Values()
	case *SinglyList:
		result.Type, result.Values = "singly-list", value.Values()
	case *DoublyList:
		result.Type, result.Values = "doubly-list", value.Values()
	case *Queue:
		result.Type, result.Values = "queue", value.Values()
	case *Stack:
		result.Type, result.Values = "stack", value.Values()
	case *AVLTree:
		result.Type, result.Values = "avl-tree", value.Values()
	case *HashTable:
		result.Type, result.Linear, result.Double = "hash-table", value.LinearEntries(), value.DoubleEntries()
	default:
		return errors.New("unsupported structure type")
	}
	encoded, err := json.MarshalIndent(result, "", "  ")
	if err != nil {
		return err
	}
	return os.WriteFile(file, encoded, 0644)
}

// LoadText reads a JSON text file and replaces the destination contents.
func LoadText(file string, destination any) error {
	content, err := os.ReadFile(file)
	if err != nil {
		return err
	}
	var source textFile
	if err = json.Unmarshal(content, &source); err != nil {
		return err
	}

	switch value := destination.(type) {
	case *Array:
		if source.Type != "array" {
			return errors.New("wrong structure type")
		}
		value.Clear()
		for _, item := range source.Values {
			value.Push(item)
		}
	case *SinglyList:
		if source.Type != "singly-list" {
			return errors.New("wrong structure type")
		}
		value.Clear()
		for _, item := range source.Values {
			value.PushTail(item)
		}
	case *DoublyList:
		if source.Type != "doubly-list" {
			return errors.New("wrong structure type")
		}
		value.Clear()
		for _, item := range source.Values {
			value.PushTail(item)
		}
	case *Queue:
		if source.Type != "queue" {
			return errors.New("wrong structure type")
		}
		value.Clear()
		for _, item := range source.Values {
			value.Push(item)
		}
	case *Stack:
		if source.Type != "stack" {
			return errors.New("wrong structure type")
		}
		value.Clear()
		for i := len(source.Values) - 1; i >= 0; i-- {
			value.Push(source.Values[i])
		}
	case *AVLTree:
		if source.Type != "avl-tree" {
			return errors.New("wrong structure type")
		}
		value.Clear()
		for _, item := range source.Values {
			value.Insert(item)
		}
	case *HashTable:
		if source.Type != "hash-table" {
			return errors.New("wrong structure type")
		}
		value.Clear()
		keys := make([]string, 0, len(source.Linear))
		for k := range source.Linear {
			keys = append(keys, k)
		}
		sort.Strings(keys)
		for _, k := range keys {
			value.InsertLinear(k, source.Linear[k])
		}
		keys = keys[:0]
		for k := range source.Double {
			keys = append(keys, k)
		}
		sort.Strings(keys)
		for _, k := range keys {
			value.InsertDouble(k, source.Double[k])
		}
	default:
		return errors.New("unsupported destination type")
	}
	return nil
}
