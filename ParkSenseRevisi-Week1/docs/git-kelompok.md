# Panduan Git Kelompok ParkSense

Dari terminal VS Code yang berada di folder utama `ParkSenseRevisi`:

```bash
git init
git add .
git commit -m "chore: inisialisasi ParkSense"
git branch -M main
git remote add origin <URL-repo-kelompok>
git push -u origin main

git switch -c feat/parksense-minggu1
git add src diagram.json platformio.ini wokwi.toml README.md
git commit -m "feat: tambah JSON dan uji respons tombol"
git push -u origin feat/parksense-minggu1
```

Ganti `<URL-repo-kelompok>` dengan alamat dari ketua kelompok/dosen. Minta setiap anggota membuat commit menggunakan akun mereka sendiri agar kontribusi tercatat. Jangan memasukkan token atau kata sandi ke berkas proyek.
