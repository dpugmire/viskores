## Validate ray-tracing channel buffer sizes

Channel buffers now reject zero channels and detect element-count overflow before
allocating or resizing storage. Buffer compaction also validates that its mask
length matches the source size and that the requested output size is valid.
These checks prevent wrapped allocation lengths and invalid compaction offsets.
