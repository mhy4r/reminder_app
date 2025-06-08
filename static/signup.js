document.getElementById("signup-form").addEventListener("submit", async (e) => {
  e.preventDefault();

  const form = new FormData(e.target);
  const params = new URLSearchParams(form).toString();

  const res = await fetch("/signup", {
    method: "POST",
    headers: { "Content-Type": "application/x-www-form-urlencoded" },
    body: params
  });

  const msg = await res.text();
  document.getElementById("message").innerHTML = msg;
});
