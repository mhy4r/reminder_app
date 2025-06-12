document.addEventListener("DOMContentLoaded", () => {
  const form = document.getElementById("login-form");

  form.addEventListener("submit", async (e) => {
    e.preventDefault();

    const formData = new FormData(form);
    const params = new URLSearchParams();
    for (const [key, value] of formData.entries()) {
      params.append(key, value);
    }

    try {
      const res = await fetch("/login", {
        method: "POST",
        body: params,
        credentials: "same-origin"
      });

      if (res.redirected) {
        window.location.href = res.url;
      } else {
        const html = await res.text();
        showError(parseError(html));
      }

    } catch (err) {
      showError("Network error. Please try again.");
    }
  });
});

function showError(message) {
  const popup = document.getElementById("error-popup");
  const msg = document.getElementById("error-message");
  msg.innerText = message;
  popup.classList.remove("hidden");
}

function closeError() {
  document.getElementById("error-popup").classList.add("hidden");
}

function parseError(html) {
  const temp = document.createElement("div");
  temp.innerHTML = html;
  const h3 = temp.querySelector("h3");
  return h3 ? h3.textContent : "Unknown error.";
}
