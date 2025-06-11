window.onload = async () => {
  const list = document.getElementById("invitation-list");

  try {
    const res = await fetch("/api/invitations");
    if (!res.ok) throw new Error("Failed to load invitations");

    const data = await res.json();
    if (data.length === 0) {
      list.innerHTML = "<p>No invitations.</p>";
      return;
    }

    data.forEach(invite => {
      const div = document.createElement("div");
      div.className = "invite";
      div.innerHTML = `
        <p><strong>${invite.title}</strong></p>
        <p>${invite.date} | ${invite.start} → ${invite.end}</p>
        <div class="buttons">
          <button class="accept" onclick="respond(${invite.id}, true)">Accept</button>
          <button class="reject" onclick="respond(${invite.id}, false)">Reject</button>
        </div>
      `;
      list.appendChild(div);
    });
  } catch (err) {
    list.innerHTML = "<p>Error loading invitations.</p>";
    console.error(err);
  }
};

async function respond(id, accepted) {
  const endpoint = accepted ? "/confirm" : "/reject";

  const res = await fetch(endpoint, {
    method: "POST",
    headers: { "Content-Type": "application/x-www-form-urlencoded" },
    body: `invitation_id=${id}`
  });

  if (res.ok) {
    alert("Response submitted.");
    window.location.reload();
  } else {
    const text = await res.text();
    alert("Error: " + text);
  }
}
