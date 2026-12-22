enum class EyeState(val code: Byte) {
    NEUTRAL(0), HAPPY(1), ANGRY(2)
}

fun setEyes(gatt: BluetoothGatt, char: BluetoothGattCharacteristic, state: EyeState) {
    val bytes = byteArrayOf(state.code)
    // misma lógica de escritura que con el LED
}
