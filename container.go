package ds

import (
	"bufio"
	"encoding/binary"
	"errors"
	"fmt"
	"io"
	"os"
	"strconv"
	"strings"
)

const maxLength = 1000000

var errBadFile = errors.New("bad file format")

type Container interface {
	Items() []string
	SetItems(items []string)
}

func Format(c Container) string {
	return strings.Join(c.Items(), " ")
}

func SaveText(c Container, fileName string) error {
	items := c.Items()
	var text strings.Builder
	fmt.Fprintln(&text, len(items))
	for _, item := range items {
		fmt.Fprintln(&text, item)
	}
	return os.WriteFile(fileName, []byte(text.String()), 0o644)
}

func LoadText(c Container, fileName string) error {
	data, err := os.ReadFile(fileName)
	if err != nil {
		return err
	}
	lines := strings.Split(string(data), "\n")
	count, err := strconv.Atoi(lines[0])
	if err != nil || count < 0 || count > len(lines)-2 {
		return errBadFile
	}
	c.SetItems(lines[1 : count+1])
	return nil
}

func SaveBinary(c Container, fileName string) error {
	items := c.Items()
	data := binary.LittleEndian.AppendUint32(nil, uint32(len(items)))
	for _, item := range items {
		data = binary.LittleEndian.AppendUint32(data, uint32(len(item)))
		data = append(data, item...)
	}
	return os.WriteFile(fileName, data, 0o644)
}

func readInt(reader io.Reader) (int, error) {
	var value int32
	if err := binary.Read(reader, binary.LittleEndian, &value); err != nil {
		return 0, err
	}
	if value < 0 || value > maxLength {
		return 0, errBadFile
	}
	return int(value), nil
}

func LoadBinary(c Container, fileName string) error {
	file, err := os.Open(fileName)
	if err != nil {
		return err
	}
	defer file.Close()

	reader := bufio.NewReader(file)
	count, err := readInt(reader)
	if err != nil {
		return err
	}

	var items []string
	for i := 0; i < count; i++ {
		length, err := readInt(reader)
		if err != nil {
			return err
		}
		item := make([]byte, length)
		if _, err := io.ReadFull(reader, item); err != nil {
			return err
		}
		items = append(items, string(item))
	}

	c.SetItems(items)
	return nil
}
