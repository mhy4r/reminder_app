const API_BASE = '';

async function apiPost(path, data) {
  const res = await fetch(API_BASE + path, {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify(data),
    credentials: 'include'
  });
  if (!res.ok) {
    const err = await res.json().catch(() => null);
    throw new Error(err?.message || res.statusText);
  }
  return res.json();
}
