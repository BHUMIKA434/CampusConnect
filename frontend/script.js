let allMentors = [];

// ===== NAVIGATION =====
function showGuest() {
    document.getElementById("choiceBox").style.display = "none";
    document.getElementById("guestSection").style.display = "block";
}

function showRegister() {
    document.getElementById("choiceBox").style.display = "none";
    document.getElementById("registerSection").style.display = "block";
}

// ===== DISPLAY =====
function displayMentors(data) {
    const container = document.getElementById("mentorList");
    container.innerHTML = "";

    if (data.length === 0) {
        container.innerHTML = "<p>No mentors found.</p>";
        return;
    }

    data.forEach((mentor, index) => {
        const card = document.createElement("div");
        card.className = index === 0 ? "card best-card" : "card";

        card.innerHTML = `
            <h3>${index === 0 ? "⭐ Best Match - " : ""}#${index + 1} ${mentor.name}</h3>
            <p><b>College:</b> ${mentor.college}</p>
            <p><b>City:</b> ${mentor.city}</p>
            <p><b>State:</b> ${mentor.state}</p>
            <p><b>Score:</b> ${mentor.score}/100</p>
            <p><b>Connection Strength:</b> ${mentor.connectionStrength}</p>
            <p><b>Reason:</b> ${mentor.reason}</p>
        `;

        container.appendChild(card);
    });
}

// ===== FETCH RECOMMENDATIONS =====
function getRecommendations() {
    const college = document.getElementById("college").value;
    const city = document.getElementById("city").value;
    const state = document.getElementById("state").value;
    const skills = document.getElementById("skills").value;
    const hobbies = document.getElementById("hobbies").value;

    const container = document.getElementById("mentorList");
    container.innerHTML = "<p>Finding best mentors...</p>";

    fetch(`http://localhost:18080/recommend?college=${encodeURIComponent(college)}&city=${encodeURIComponent(city)}&state=${encodeURIComponent(state)}&skills=${encodeURIComponent(skills)}&hobbies=${encodeURIComponent(hobbies)}`)
        .then(res => res.json())
      .then(data => {
    data.sort((a, b) => {
        if (b.score !== a.score) return b.score - a.score;
        return a.distance - b.distance;
    });

    allMentors = data;
    displayMentors(data.slice(0, 5));

    // ⭐ ADD THIS LINE HERE
    document.getElementById("clearBtn").style.display = "inline-block";
        })
        .catch(err => {
            container.innerHTML = "<p style='color:red;'>Server error.</p>";
            console.error(err);
        });
}

// ===== REGISTER =====
function registerMentor() {
    const name = document.getElementById("m_name").value;
    const college = document.getElementById("m_college").value;
    const city = document.getElementById("m_city").value;
    const state = document.getElementById("m_state").value;
    const skills = document.getElementById("m_skills").value;
    const hobbies = document.getElementById("m_hobbies").value;

    fetch("http://localhost:18080/register", {
        method: "POST",
        headers: {
            "Content-Type": "application/json"
        },
        body: JSON.stringify({
            name, college, city, state, skills, hobbies
        })
    })
    .then(res => {
        if (!res.ok) throw new Error("Failed");
        return res.text();
    })
    .then(msg => {
        alert("✅ Registered successfully!");

        // Reset + go back
        document.getElementById("registerSection").style.display = "none";
        document.getElementById("choiceBox").style.display = "block";
    })
    .catch(err => {
        alert("❌ Registration failed");
        console.error(err);
    });
}
function resetGuest() {
    document.getElementById("college").value = "";
    document.getElementById("city").value = "";
    document.getElementById("state").value = "";
    document.getElementById("skills").value = "";
    document.getElementById("hobbies").value = "";

    document.getElementById("mentorList").innerHTML = "";
    allMentors = [];
}