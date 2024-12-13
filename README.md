[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/OxmXQmdu)
# PurryMail
> Tugas Besar - IF2110 Algoritma dan Struktur Data 2024

## Daftar Isi
- [Penjelasan Singkat Program](#penjelasan-ringkas-program)
- [Cara Kompilasi Program](#cara-kompilasi-program)
- [Cara Menjalankan Program](#cara-menjalankan-program)
- [Pembagian Tugas](#pembagian-tugas)
- [Daftar Fitur](#daftar-fitur)


## Penjelasan Ringkas Program
PurryMail adalah aplikasi pengelola email yang dimulai dengan meminta pengguna memasukkan folder konfigurasi. Setelah berhasil memuat konfigurasi, pengguna dapat mengetik help; untuk melihat menu utama. Menu ini mencakup berbagai fitur, seperti keluar dari aplikasi (quit;), mendaftar akun baru (register;), login ke akun (login;), logout (logout;), mengelola draft email (draft;), mengakses inbox (inbox;), melihat status kepentingan email (status_kepentingan;), menerima notifikasi terkini (notifikasi;), menyimpan perubahan (save;), memuat konfigurasi sebelumnya (load;), melihat daftar pengguna (displayls;), melihat daftar draft email (displaydin;), menampilkan informasi akun yang sedang login (user;), serta mengelola jadwal (jadwal;).

## Cara Kompilasi Program
```console
make
```

## Cara Run & Kompilasi Program
```console
make run
```

## Cara Menjalankan Program
Untuk menggunakan aplikasi, pengguna harus terlebih dahulu mendaftar melalui register; dengan memasukkan email dan password, yang kemudian disimpan ke file konfigurasi. Setelah mendaftar, pengguna dapat login melalui login; dengan memasukkan email dan password valid. Setelah login berhasil, notifikasi terkait email aktif akan ditampilkan, dan pengguna dapat melihat informasi akun yang sedang login dengan mengetik user;.

Fitur draft memungkinkan pengguna untuk membuat, melihat, mengedit, dan menghapus draft email. Dengan mengetik draft;, pengguna dapat memilih sub-menu seperti buat_draft; untuk membuat draft baru, lihat_draft; untuk melihat draft yang ada, dan ubah_draft; untuk mengedit draft. Tersedia juga fitur undo; dan redo; untuk membatalkan atau mengulang perubahan. Draft yang selesai dapat dikirim dengan kirim_draft;, dienkripsi dengan enkripsi;, atau dibatalkan dengan batal;.

Fitur inbox dapat diakses dengan mengetik inbox;. Pengguna bisa melihat daftar email masuk melalui daftar_inbox;, membaca email dengan baca_pesan;, membalas email dengan balas_pesan;, serta menandai atau menghapus tanda bintang pada email dengan star; dan unstar;. Jika ada email terenkripsi, pengguna dapat membacanya dengan baca_pesan; lalu mendekripsinya menggunakan dekripsi;.

Fitur lain seperti jadwal memungkinkan pengguna untuk melihat dan mengelola jadwal kegiatan dengan mengetik jadwal;. Sub-menu seperti tampilkan_jadwal;, tampilkan_semua;, dan ubah_jadwal; membantu pengguna mengatur jadwal mereka. Selain itu, pengguna dapat melihat daftar user dengan displayls;, daftar draft email dengan displaydin;, serta memeriksa status kepentingan email dengan status_kepentingan;.

Setelah selesai, pengguna dapat menyimpan perubahan ke file konfigurasi dengan save; atau memuat ulang konfigurasi sebelumnya dengan load;. Untuk keluar dari akun aktif, pengguna dapat mengetik logout;, sedangkan untuk keluar dari aplikasi, pengguna dapat menggunakan quit;.

## Pembagian Tugas
| Nama                            | NIM       | Fitur         |
|---------------------------------|-----------|---------------|
| Nathan Jovial Hartono           | 13523032  | Pengguna, Integrasi Main (pengguna, draft, status_kepentingan notifikasi, dll), Scheduling, Makefile, Debugging, Laporan   |
| Adhimas Aryo Bimo               | 13523052  | Save & Load, Integrasi Main (inbox, jadwal kesibukan, dll), Balas Email   |
| Angelina Efrina Prahastaputri   | 13523060  | Status Kepentingan, Notifikasi, Laporan, Jadwal Kesibukan   |
| Anella Utari Gunadi             | 13523078  | Inbox Utama Email, Baca Email, Starred Email, Laporan   |
| Muhammad Izzat Jundy            | 13523092  | Buat Draft Email, Enkripsi, Laporan   |



## Daftar Fitur
| Fitur               | Status Pengerjaan    |
|---------------------|----------------------|
| Inisialisasi        | Selesai              |
| Perintah            | Selesai              |
| Pengguna            | Selesai              |
| Draft Email         | Selesai              |
| Inbox Utama Email   | Selesai              |
| Balas Email         | Selesai              |
| Status Kepentingan  | Selesai              |
| Notifikasi          | Selesai              |
| Save & Load         | Selesai              |
| Starred Email       | Selesai              |
| Enkripsi            | Selesai              |
| Jadwal Kesibukan    | Selesai              |
| Scheduling          | Selesai              |