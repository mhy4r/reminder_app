window.apiPost = async function(path, data) {
  const formBody = new URLSearchParams();
  for (const key in data) {
    formBody.append(key, data[key]);
  }

  const res = await fetch(path, {
    method: 'POST',
    headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
    body: formBody.toString(),
    credentials: 'include'
  });

  if (!res.ok) {
    const text = await res.text();
    throw new Error(text || res.statusText);
  }

  return res.text();
};
