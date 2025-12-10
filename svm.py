# ============================
# Install dan Import Library
# ============================
!pip install micromlgen

from micromlgen import port
import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
import seaborn as sns
from sklearn.model_selection import train_test_split
from sklearn.svm import SVC
from sklearn.preprocessing import StandardScaler
from sklearn.metrics import accuracy_score, classification_report, confusion_matrix
from sklearn.utils import resample
from sklearn.decomposition import PCA
from google.colab import files

# ============================
# Upload & Load Dataset
# ============================
uploaded = files.upload()
file_name = list(uploaded.keys())[0]
data = pd.read_csv(file_name)
print("Kolom-kolom data:", data.columns.tolist())
print("Preview Data:")
print(data.head())

# ============================
# Fungsi Labeling Biner (1 = Subur, 0 = Tidak Subur)
# ============================
def classify_soil(row):
    score = 0

    # pH Subur: 7–8.5
    if 7 <= row['pH'] <= 8.5:
        score += 1

    # Kelembapan Subur: 21%–40%
    if 21 <= row['Kelembapan'] <= 40:
        score += 1

    # Konduktivitas Subur: < 2000 µS/cm
    if row['Konduktivitas'] < 2000:
        score += 1

    # Suhu Subur: 20°C–25°C
    if 20 <= row['Suhu'] <= 25:
        score += 1

    # Jika 3 atau lebih parameter masuk kategori "Subur", maka subur
    return 1 if score >= 3 else 0

# ============================
# Labeling dan Oversampling
# ============================
data['Kesuburan'] = data.apply(classify_soil, axis=1)

# Oversample agar dataset seimbang
subur = data[data['Kesuburan'] == 1]
tidak_subur = data[data['Kesuburan'] == 0]
max_len = max(len(subur), len(tidak_subur))

subur_os = resample(subur, replace=True, n_samples=max_len, random_state=42)
tidak_subur_os = resample(tidak_subur, replace=True, n_samples=max_len, random_state=42)
data_balanced = pd.concat([subur_os, tidak_subur_os])

print("\nDistribusi setelah oversampling:")
print(data_balanced['Kesuburan'].value_counts())

# ============================
# Split & Normalisasi
# ============================
X = data_balanced[['pH', 'Kelembapan', 'Suhu', 'Konduktivitas']]
y = data_balanced['Kesuburan']

X_train, X_test, y_train, y_test = train_test_split(X, y, test_size=0.2, random_state=42)

scaler = StandardScaler()
X_train_scaled = scaler.fit_transform(X_train)
X_test_scaled = scaler.transform(X_test)

# ============================
# Model SVM
# ============================
model = SVC(kernel='linear', gamma=0.0000001)
model.fit(X_train_scaled, y_train)

# ============================
# Evaluasi
# ============================
y_pred = model.predict(X_test_scaled)

# Akurasi
print("\nAkurasi Testing: {:.2f}".format(accuracy_score(y_test, y_pred)))

# Classification Report
print("\nClassification Report:")
print(classification_report(y_test, y_pred, target_names=["Tidak Subur", "Subur"], zero_division=0))

# Confusion Matrix
cm = confusion_matrix(y_test, y_pred)
plt.figure(figsize=(6, 4))
sns.heatmap(cm, annot=True, fmt='d', cmap='YlGnBu', xticklabels=["Tidak Subur", "Subur"], yticklabels=["Tidak Subur", "Subur"])
plt.title('Confusion Matrix')
plt.xlabel('Prediksi')
plt.ylabel('Aktual')
plt.show()

# ============================
# Precision, Recall, F1-Score Manual
# ============================
tn, fp, fn, tp = confusion_matrix(y_test, y_pred).ravel()

precision = tp / (tp + fp) if (tp + fp) != 0 else 0
recall = tp / (tp + fn) if (tp + fn) != 0 else 0
f1 = 2 * (precision * recall) / (precision + recall) if (precision + recall) != 0 else 0

print("\n=== Evaluasi Manual ===")
print(f"Precision: {precision:.4f}")
print(f"Recall:    {recall:.4f}")
print(f"F1-Score:  {f1:.4f}")

# ============================
# Visualisasi PCA
# ============================
pca = PCA(n_components=2)
X_pca = pca.fit_transform(scaler.transform(X))
plt.figure(figsize=(7, 5))
sns.scatterplot(x=X_pca[:, 0], y=X_pca[:, 1], hue=y, palette='Set1')
plt.title("Visualisasi PCA 2D (Kesuburan Tanah Biner)")
plt.xlabel("PC 1")
plt.ylabel("PC 2")
plt.show()

# ============================
# Simpan Hasil Prediksi
# ============================
results = X_test.copy()
results['Kelas Aktual'] = y_test.values
results['Kelas Prediksi'] = y_pred
results.to_csv("hasil_prediksi_kesuburan_biner.csv", index=False)
print("\n📁 Hasil disimpan sebagai 'hasil_prediksi_kesuburan_biner.csv'")

# ============================
# Export Model ke C++ (micromlgen)
# ============================
model_code = port(model)
with open("SVMKesuburan.h", "w") as f:
    f.write(model_code)

print("\n📦 Berikut adalah isi model SVM dalam format header C++:\n")
print(model_code)

print("\n✅ Model berhasil diekspor ke file 'SVMKesuburan.h'")
