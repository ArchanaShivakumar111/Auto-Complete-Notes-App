let trie = JSON.parse(localStorage.getItem("trieData")) || {};
let nextWordMap = JSON.parse(localStorage.getItem("nextWordMap")) || {};

const wordInput = document.getElementById("wordInput");
const addBtn = document.getElementById("addBtn");
const delBtn = document.getElementById("delBtn");
const resetBtn = document.getElementById("resetBtn");
const noteInput = document.getElementById("noteInput");
const wordList = document.getElementById("wordList");
const predictionBar = document.getElementById("predictionBar");
const autoBox = document.getElementById("autocomplete");

// Convert legacy nextWordMap if array-based
for (const key in nextWordMap) {
  if (Array.isArray(nextWordMap[key])) {
    const converted = {};
    nextWordMap[key].forEach((w) => (converted[w] = 1));
    nextWordMap[key] = converted;
  }
}

// Save + render
function saveTrie() {
  localStorage.setItem("trieData", JSON.stringify(trie));
  localStorage.setItem("nextWordMap", JSON.stringify(nextWordMap));
  renderDictionary();
}

function addWord(word) {
  word = word.toLowerCase();
  trie[word] = (trie[word] || 0) + 1;
  saveTrie();
}

function deleteWord(word) {
  delete trie[word.toLowerCase()];
  saveTrie();
}

function resetSample() {
  trie = {
    note: 4, notebook: 2, notice: 1, node: 3, night: 2, nice: 5, name: 1, my: 3, is: 2, am: 1
  };
  nextWordMap = {
    i: { am: 3, have: 2, was: 1 },
    am: { having: 3, eating: 2, fine: 1 },
    a: { burger: 3, pizza: 2, snack: 1 }
  };
  saveTrie();
}

function renderDictionary() {
  const sorted = Object.entries(trie).sort((a, b) => b[1] - a[1]);
  wordList.innerHTML = sorted.map(([w, f]) => `<li><span>${w}</span><span>${f}</span></li>`).join("");
}

// Autocomplete suggestions for current word
function showAutocomplete(prefix) {
  if (!prefix) { autoBox.innerHTML = ""; return; }
  const matches = Object.keys(trie)
    .filter(w => w.startsWith(prefix.toLowerCase()))
    .slice(0, 5);

  autoBox.innerHTML = matches
    .map(w => `<li onclick="selectAutocomplete('${w}')">${w}</li>`)
    .join("");
}

// Prediction bar for next words
function showPredictions() {
  const words = noteInput.value.trim().split(/\s+/);
  const last = words[words.length - 1]?.toLowerCase();
  const nextMap = nextWordMap[last] || {};

  const entries = Object.entries(nextMap);
  if (entries.length) {
    predictionBar.innerHTML = entries
      .slice(-3)
      .reverse()
      .map(([w, freq]) => `<span class="predChip" onclick="insertPrediction('${w}')">${w} <small>(${freq})</small></span>`)
      .join("");
  } else {
    predictionBar.innerHTML = "";
  }
}

function selectAutocomplete(word) {
  const sentence = noteInput.value.split(" ");
  sentence[sentence.length - 1] = word;
  noteInput.value = sentence.join(" ") + " ";
  autoBox.innerHTML = "";
  showPredictions();
}

function insertPrediction(word) {
  noteInput.value += (noteInput.value.endsWith(" ") ? "" : " ") + word + " ";
  showPredictions();
}

// Learn new words dynamically
noteInput.addEventListener("keydown", (e) => {
  if (e.key === " " || e.key === "Enter") {
    const words = noteInput.value.trim().split(/\s+/);
    const len = words.length;
    const newWord = words[len - 1]?.toLowerCase();

    if (newWord) addWord(newWord);

    if (len > 1) {
      const prev = words[len - 2].toLowerCase();
      const curr = words[len - 1].toLowerCase();
      if (!nextWordMap[prev]) nextWordMap[prev] = {};
      nextWordMap[prev][curr] = (nextWordMap[prev][curr] || 0) + 1;
    }
    saveTrie();
  }
});

// Handle typing
noteInput.addEventListener("input", (e) => {
  const value = e.target.value.trim();
  const words = value.split(/\s+/);
  const lastWord = words[words.length - 1];
  if (lastWord) showAutocomplete(lastWord);
  else autoBox.innerHTML = "";
  showPredictions();
});

// Toolbar buttons
addBtn.addEventListener("click", () => {
  if (wordInput.value.trim()) {
    addWord(wordInput.value.trim());
    wordInput.value = "";
  }
});
delBtn.addEventListener("click", () => {
  if (wordInput.value.trim()) {
    deleteWord(wordInput.value.trim());
    wordInput.value = "";
  }
});
resetBtn.addEventListener("click", resetSample);

// Initialize
renderDictionary();
showPredictions();
console.log("✅ Autocomplete + Next-word predictions ready.");