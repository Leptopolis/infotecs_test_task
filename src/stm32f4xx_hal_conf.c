void DMA1_Stream2_IRQHandler(void) {
    HAL_DMA_IRQHandler(&hdma_spi1_rx);
}
void DMA1_Stream3_IRQHandler(void) {
    HAL_DMA_IRQHandler(&hdma_spi1_tx);
}
void SPI1_IRQHandler(void) {
    HAL_SPI_IRQHandler(&hspi1);
}