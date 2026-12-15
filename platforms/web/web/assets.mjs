function database() {
  return new Promise((resolve, reject) => {
    const open = indexedDB.open('thkkd-assets', 1);
    open.onupgradeneeded = () => open.result.createObjectStore('resources');
    open.onsuccess = () => resolve(open.result);
    open.onerror = () => reject(open.error);
  });
}

export async function installed(files) {
  const db = await database();
  try {
    return await new Promise((resolve, reject) => {
      const tx = db.transaction('resources', files ? 'readwrite' : 'readonly');
      const store = tx.objectStore('resources');
      if (files) store.clear();
      const op = files ? store.put(files, 'archives') : store.get('archives');
      tx.oncomplete = () => resolve(op.result);
      tx.onabort = () => reject(tx.error);
    });
  } finally {
    db.close();
  }
}
