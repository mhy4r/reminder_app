document.getElementById("report-form").addEventListener("submit", async function (e) {
  e.preventDefault();

  const form = new FormData(this);
  const query = new URLSearchParams();

  for (const [key, value] of form.entries()) {
    if (value.trim()) query.append(key, value.trim());
  }

  const res = await fetch("/api/report?" + query.toString());
  const text = await res.text();

  document.getElementById("results").innerText = text;
});
