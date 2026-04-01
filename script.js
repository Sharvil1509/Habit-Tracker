
// --- Habit Tracker Logic ---
let habits = {}; // { name: { logs: [{date, completed}] } }
let undoStack = [];

function addHabit(e) {
    if (e) e.preventDefault();
    const name = document.getElementById('habit-name').value.trim();
    const resultDiv = document.getElementById('add-habit-result');
    if (!name) {
        resultDiv.innerHTML = 'Habit name cannot be empty!';
        resultDiv.style.color = '#d63031';
        return;
    }
    if (habits[name]) {
        resultDiv.innerHTML = 'Habit already exists!';
        resultDiv.style.color = '#d63031';
        return;
    }
    habits[name] = { logs: [] };
    resultDiv.innerHTML = `Habit <b>"${name}"</b> added!`;
    resultDiv.style.color = '#00b894';
    document.getElementById('habit-name').value = '';
}

function logProgress(e) {
    if (e) e.preventDefault();
    const name = document.getElementById('log-habit-name').value.trim();
    const date = document.getElementById('log-habit-date').value;
    const done = document.getElementById('log-habit-done').checked;
    const resultDiv = document.getElementById('habit-result');
    if (!name) {
        resultDiv.innerHTML = 'Enter habit name!';
        resultDiv.style.color = '#d63031';
        return;
    }
    if (!habits[name]) {
        resultDiv.innerHTML = 'Habit not found! Please add the habit first.';
        resultDiv.style.color = '#d63031';
        return;
    }
    if (!date) {
        resultDiv.innerHTML = 'Enter a date!';
        resultDiv.style.color = '#d63031';
        return;
    }
    if (habits[name].logs.some(l => l.date === date)) {
        resultDiv.innerHTML = 'You already logged this habit for that date!';
        resultDiv.style.color = '#d63031';
        return;
    }
    habits[name].logs.push({ date, completed: done });
    undoStack.push({ name, log: { date, completed: done } });
    resultDiv.innerHTML = `Progress logged for "${name}" on ${date}.`;
    resultDiv.style.color = '#00b894';
    document.getElementById('log-habit-name').value = '';
    document.getElementById('log-habit-date').value = '';
    document.getElementById('log-habit-done').checked = false;
    hideForms();
}

function showAddHabit() {
    hideForms();
    document.getElementById('add-habit-form').style.display = 'flex';
    document.getElementById('add-habit-result').innerHTML = '';
}

function showLogProgress() {
    hideForms();
    document.getElementById('log-progress-form').style.display = 'flex';
    document.getElementById('habit-result').innerHTML = '';
}

function hideForms() {
    document.getElementById('add-habit-form').style.display = 'none';
    document.getElementById('log-progress-form').style.display = 'none';
}

function showStats() {
    hideForms();
    let name = prompt('Enter habit name (e.g., Exercise):');
    if (!name || !habits[name]) {
        document.getElementById('habit-result').innerHTML = 'Habit not found!';
        document.getElementById('habit-result').style.color = '#d63031';
        return;
    }
    const logs = habits[name].logs;
    const total = logs.length;
    const completed = logs.filter(l => l.completed).length;
    let streak = 0;
    for (let i = logs.length - 1; i >= 0; i--) {
        if (logs[i].completed) streak++;
        else break;
    }
    document.getElementById('habit-result').innerHTML =
        `Habit: <b>${name}</b><br>Total Days Tracked: ${total}<br>Completion Rate: ${(total ? (completed/total*100).toFixed(2) : 0)}%<br>Current Streak: ${streak} days`;
    document.getElementById('habit-result').style.color = '#00b894';
}

function rankHabits() {
    hideForms();
    let arr = Object.entries(habits).map(([name, h]) => {
        const total = h.logs.length;
        const completed = h.logs.filter(l => l.completed).length;
        return { name, rate: total ? completed/total : 0 };
    });
    arr.sort((a, b) => b.rate - a.rate);
    if (arr.length === 0) {
        document.getElementById('habit-result').innerHTML = 'No habits to rank!';
        document.getElementById('habit-result').style.color = '#d63031';
        return;
    }
    let html = '<b>Top Habits</b><br>';
    arr.forEach((h, i) => {
        html += `${i+1}. ${h.name} (${(h.rate*100).toFixed(1)}%)<br>`;
    });
    document.getElementById('habit-result').innerHTML = html;
    document.getElementById('habit-result').style.color = '#00b894';
}

function undoLast() {
    hideForms();
    if (!undoStack.length) {
        document.getElementById('habit-result').innerHTML = 'Nothing to undo!';
        document.getElementById('habit-result').style.color = '#d63031';
        return;
    }
    const last = undoStack.pop();
    const logs = habits[last.name]?.logs;
    if (logs && logs.length) logs.pop();
    document.getElementById('habit-result').innerHTML = `Last log for "${last.name}" undone.`;
    document.getElementById('habit-result').style.color = '#00b894';
}

function saveData() {
    hideForms();
    document.getElementById('habit-result').innerHTML = 'Data saved locally (demo only).';
    document.getElementById('habit-result').style.color = '#00b894';
}

// Smooth scroll for anchor links
document.querySelectorAll('a[href^="#"]').forEach(anchor => {
    anchor.addEventListener('click', function(e) {
        e.preventDefault();
        document.querySelector(this.getAttribute('href')).scrollIntoView({
            behavior: 'smooth'
        });
    });
});

// Fade-in animation on scroll
const faders = document.querySelectorAll('section');
const appearOptions = { threshold: 0.2 };
const appearOnScroll = new IntersectionObserver(function(entries, observer) {
    entries.forEach(entry => {
        if (!entry.isIntersecting) return;
        entry.target.style.opacity = 1;
        entry.target.style.transform = 'none';
        observer.unobserve(entry.target);
    });
}, appearOptions);

faders.forEach(section => {
    section.style.opacity = 0;
    section.style.transform = 'translateY(30px)';
    appearOnScroll.observe(section);
});