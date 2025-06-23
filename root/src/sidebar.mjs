class CircularBuffer {
  constructor(size) {
    this.size = size;
    this.buffer = new Array(size);
    this.head = 0;
    this.count = 0;
  }

  push(item) {
    this.buffer[this.head] = item;
    this.head = (this.head + 1) % this.size;
    if (this.count < this.size) this.count++;
  }

  toString() {
    let str = "";
    for (let i = 0; i < this.count; i++) {
      const idx = (this.head - this.count + i + this.size) % this.size;
      str += this.buffer[idx]
    }
    return str;
  }
}

const buffer = new CircularBuffer(500);

window.electronAPI.onUpdateQuaternion((value) => {
  const output = document.getElementById('output');
  buffer.push(formatQuaternion(value) + '\n');
  output.value = buffer.toString();
  output.scrollTop = output.scrollHeight;
})


function formatQuaternion(q) {
  if (!(q instanceof Float32Array) || q.length !== 4) {
    throw new Error("Expected a Float32Array with 4 elements");
  }

  const labels = ['x', 'y', 'z', 'w'];
  // Format each component to 3 decimal places
  const parts = Array.from(q).map((val, idx) =>
    `${labels[idx]}:${val.toFixed(3)}`
  );

  return parts.join(' ');
}

