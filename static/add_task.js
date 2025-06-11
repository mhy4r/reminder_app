document.addEventListener("DOMContentLoaded", () => {
  document.getElementById("toggle-desc").addEventListener("click", () => {
    const desc = document.getElementById("desc-container");
    desc.style.display = desc.style.display === "none" ? "block" : "none";
  });
});
