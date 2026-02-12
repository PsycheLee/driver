/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2026. All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */
#include "vpc_pipe_comm.h"
#include "dvpp_cmdlist_log.h"
#include "dvpp_cmdlist_define.h"
#include <securec.h>
#include "vpc_default_cfg.h"

uint64_t get_cvdr_base_addr(const vpc_pipe_pic_info_t *pic, const vpc_fmt_info_t *fmt_info,
    uint32_t wstride[COLOR_CHANNEL_NUM], uint32_t top, uint32_t left, uint32_t port)
{
    uint64_t top_offset;
    uint64_t left_offset;
    uint64_t chn0_offset;
    uint64_t chn1_offset;
    uint64_t chn2_offset;
    uint64_t y_step = vpc_pipe_get_pixel_step(fmt_info, Y_DIR);

    if (port == PORT0) {
        top_offset = (uint64_t)(wstride[PORT0]) * top;
        left_offset = vpc_pipe_get_offset(fmt_info, left, PORT0);
    } else if (port == PORT1) {
        chn0_offset = (uint64_t)(wstride[PORT0]) * pic->picture_height_stride;
        chn1_offset = (uint64_t)(wstride[PORT1]) * (top / y_step);
        top_offset = chn0_offset + chn1_offset;
        left_offset = vpc_pipe_get_offset(fmt_info, left, PORT1);
    } else {
        chn0_offset = (uint64_t)(wstride[PORT0]) * pic->picture_height_stride;
        chn1_offset = (uint64_t)(wstride[PORT1]) * (pic->picture_height_stride / y_step);
        chn2_offset = (uint64_t)(wstride[PORT2]) * (top / y_step);
        top_offset =  chn0_offset + chn1_offset + chn2_offset;
        left_offset = vpc_pipe_get_offset(fmt_info, left, PORT2);
    }

    return (uint64_t)(uintptr_t)(pic->picture_address) + top_offset + left_offset;
}

uint64_t get_cvdr_base_addr_with_lelvel2_pointer(const vpc_pipe_pic_info_t *pic, const vpc_fmt_info_t *fmt_info,
    uint32_t wstride[COLOR_CHANNEL_NUM], uint32_t top, uint32_t left, uint32_t port, uint32_t en_lelvel2_pointer)
{
    if (en_lelvel2_pointer) {
        return (uint64_t)(uintptr_t)(pic->picture_address) + port * sizeof(uint64_t);
    }
    return get_cvdr_base_addr(pic, fmt_info, wstride, top, left, port);
}

static void vpc_pipe_set_input_cvdr_port(
    const vpc_pipe_ctx_t *ctx, uint32_t wstride[COLOR_CHANNEL_NUM], uint32_t port)
{
    uint32_t du = vpc_pipe_get_du_val(&SRC_FMTCFG_(ctx), port);
    uint32_t line_size = vpc_pipe_get_line_size(&SRC_FMTCFG_(ctx), SRCROI_(ctx).width, port);
    uint32_t frame_height = vpc_pipe_get_frame_height(&SRC_FMTCFG_(ctx), SRCROI_(ctx).height, port);
    uint32_t stride = wstride[port];
    uint32_t en_lelvel2_pointer = PIPELINE_(ctx).kernel.level2Pointer.srcEn;

    uint64_t addr = get_cvdr_base_addr_with_lelvel2_pointer(
        &SRCPIC_(ctx), &SRC_FMTCFG_(ctx), wstride, SRCROI_(ctx).vmin, SRCROI_(ctx).hmin, port, en_lelvel2_pointer);

    if ((PIPELINE_(ctx).kernel.flip.enY != 0) && (PIPELINE_(ctx).kernel.flip.isPreY != 0)) {
        CHANNEL_(ctx).cvdr.vp.rd[port].yflipEn = 1;
        addr = get_cvdr_base_addr_with_lelvel2_pointer(&SRCPIC_(ctx),
            &SRC_FMTCFG_(ctx),
            wstride,
            SRCPIC_(ctx).picture_height - 1,
            SRCROI_(ctx).hmin,
            port,
            en_lelvel2_pointer);
    }

    CHANNEL_(ctx).cvdr.vp.rd[port].du = du;
    CHANNEL_(ctx).cvdr.vp.rd[port].lineSize = line_size - 1;
    CHANNEL_(ctx).cvdr.vp.rd[port].frameSize = frame_height - 1;
    CHANNEL_(ctx).cvdr.vp.rd[port].stride = stride - 1;
    CHANNEL_(ctx).cvdr.vp.rd[port].addr = addr;
}

void vpc_pipe_set_in0_cvdr_channel(const vpc_pipe_ctx_t *ctx)
{
    uint32_t wstride[COLOR_CHANNEL_NUM] = {0};

    wstride[PORT0] = vpc_pipe_get_stride(&SRC_FMTCFG_(ctx), SRCPIC_(ctx).picture_width_stride, PORT0);
    wstride[PORT1] = vpc_pipe_get_stride(&SRC_FMTCFG_(ctx), SRCPIC_(ctx).picture_width_stride, PORT1);
    wstride[PORT2] = vpc_pipe_get_stride(&SRC_FMTCFG_(ctx), SRCPIC_(ctx).picture_width_stride, PORT2);

    CHANNEL_(ctx).cvdr.vp.rd[PORT0].pixelFmt = vpc_pipe_get_pixel_fmt(&SRC_FMTCFG_(ctx), PORT0);
    CHANNEL_(ctx).cvdr.vp.rd[PORT1].pixelFmt = vpc_pipe_get_pixel_fmt(&SRC_FMTCFG_(ctx), PORT1);
    CHANNEL_(ctx).cvdr.vp.rd[PORT2].pixelFmt = vpc_pipe_get_pixel_fmt(&SRC_FMTCFG_(ctx), PORT2);

    vpc_pipe_set_input_cvdr_port(ctx, wstride, PORT0);

    if (vpc_pipe_get_pixel_fmt(&SRC_FMTCFG_(ctx), PORT1) != IDEL) {
        vpc_pipe_set_input_cvdr_port(ctx, wstride, PORT1);
    }

    if (vpc_pipe_get_pixel_fmt(&SRC_FMTCFG_(ctx), PORT2) != IDEL) {
        vpc_pipe_set_input_cvdr_port(ctx, wstride, PORT2);
    }

    // swap功能无法交换port0和port2的数据，需要软件交换二者地址
    if (vpc_pipe_get_fmt_rank(&SRC_FMTCFG_(ctx)) == BGR_PLANAR) {
        struct VP_RD tmp_rd = CHANNEL_(ctx).cvdr.vp.rd[PORT0];
        CHANNEL_(ctx).cvdr.vp.rd[PORT0] = CHANNEL_(ctx).cvdr.vp.rd[PORT2];
        CHANNEL_(ctx).cvdr.vp.rd[PORT2] = tmp_rd;
    }

    // swap功能无法交换port1和port2的数据，需要软件交换二者地址，适配yvu planner格式
    if (vpc_pipe_get_fmt_rank(&SRC_FMTCFG_(ctx)) == YVU_PLANAR) {
        struct VP_RD tmp_rd = CHANNEL_(ctx).cvdr.vp.rd[PORT1];
        CHANNEL_(ctx).cvdr.vp.rd[PORT1] = CHANNEL_(ctx).cvdr.vp.rd[PORT2];
        CHANNEL_(ctx).cvdr.vp.rd[PORT2] = tmp_rd;
    }
}

static void vpc_pipe_set_input_cvdr_port_by_apart_info(
    const vpc_pipe_ctx_t *ctx, uint32_t port)
{
    uint32_t du = vpc_pipe_get_du_val(&SRC_FMTCFG_(ctx), port);
    uint32_t line_size = vpc_pipe_get_line_size(&SRC_FMTCFG_(ctx), SRC_APARTPIC_(ctx).width, port);
    uint32_t frame_height = vpc_pipe_get_frame_height(&SRC_FMTCFG_(ctx), SRC_APARTPIC_(ctx).height, port);
    uint64_t addr = SRC_APARTPIC_(ctx).addr[port];
    uint32_t stride = SRC_APARTPIC_(ctx).stride[port];

    CHANNEL_(ctx).cvdr.vp.rd[port].du = du;
    CHANNEL_(ctx).cvdr.vp.rd[port].lineSize = line_size - 1;
    CHANNEL_(ctx).cvdr.vp.rd[port].frameSize = frame_height - 1;
    CHANNEL_(ctx).cvdr.vp.rd[port].stride = stride - 1;
    CHANNEL_(ctx).cvdr.vp.rd[port].addr = addr;
}

void vpc_pipe_set_in0_cvdr_channel_by_apart_info(const vpc_pipe_ctx_t *ctx)
{
    CHANNEL_(ctx).cvdr.vp.rd[PORT0].pixelFmt = vpc_pipe_get_pixel_fmt(&SRC_FMTCFG_(ctx), PORT0);
    CHANNEL_(ctx).cvdr.vp.rd[PORT1].pixelFmt = vpc_pipe_get_pixel_fmt(&SRC_FMTCFG_(ctx), PORT1);
    CHANNEL_(ctx).cvdr.vp.rd[PORT2].pixelFmt = vpc_pipe_get_pixel_fmt(&SRC_FMTCFG_(ctx), PORT2);

    vpc_pipe_set_input_cvdr_port_by_apart_info(ctx, PORT0);

    if (vpc_pipe_get_pixel_fmt(&SRC_FMTCFG_(ctx), PORT1) != IDEL) {
        vpc_pipe_set_input_cvdr_port_by_apart_info(ctx, PORT1);
    }

    if (vpc_pipe_get_pixel_fmt(&SRC_FMTCFG_(ctx), PORT2) != IDEL) {
        vpc_pipe_set_input_cvdr_port_by_apart_info(ctx, PORT2);
    }
}

static void vpc_pipe_set_output_cvdr_port(
    const vpc_pipe_ctx_t *ctx, uint32_t top_off, uint32_t left_off, uint32_t paste_width,
    uint32_t wstride[COLOR_CHANNEL_NUM], uint32_t chn, uint32_t port, uint32_t port_step)
{
    uint32_t port_idx = port + chn * port_step;
    uint32_t line_size = vpc_pipe_get_line_size(&DST_FMTCFG_(ctx, chn), paste_width, port);
    uint32_t en_lelvel2_pointer = PIPELINE_(ctx).kernel.level2Pointer.dstEn;

    uint64_t addr = get_cvdr_base_addr_with_lelvel2_pointer(
        &DSTPIC_(ctx, chn), &DST_FMTCFG_(ctx, chn), wstride, top_off, left_off, port, en_lelvel2_pointer);
    uint32_t stride = wstride[port];

    if ((PIPELINE_(ctx).kernel.flip.enY != 0) && (PIPELINE_(ctx).kernel.flip.isPreY == 0)) {
        CHANNEL_(ctx).cvdr.vp.wr[port].yflipEn = 1;
        addr = get_cvdr_base_addr_with_lelvel2_pointer(
            &DSTPIC_(ctx, chn), &DST_FMTCFG_(ctx, chn), wstride, DSTPIC_(ctx, chn).picture_height - 1, left_off, port, en_lelvel2_pointer);
    }

    CHANNEL_(ctx).cvdr.vp.wr[port_idx].lineSize = line_size - 1;
    CHANNEL_(ctx).cvdr.vp.wr[port_idx].stride = stride - 1;
    CHANNEL_(ctx).cvdr.vp.wr[port_idx].addr = addr;
}

void vpc_pipe_set_paste(const vpc_pipe_ctx_t *ctx, uint32_t top_off, uint32_t left_off, uint32_t width, uint32_t chn)
{
    uint32_t wstride[COLOR_CHANNEL_NUM] = {0};

    wstride[PORT0] = vpc_pipe_get_stride(&DST_FMTCFG_(ctx, chn), DSTPIC_(ctx, chn).picture_width_stride, PORT0);
    wstride[PORT1] = vpc_pipe_get_stride(&DST_FMTCFG_(ctx, chn), DSTPIC_(ctx, chn).picture_width_stride, PORT1);
    wstride[PORT2] = vpc_pipe_get_stride(&DST_FMTCFG_(ctx, chn), DSTPIC_(ctx, chn).picture_width_stride, PORT2);

    CHANNEL_(ctx).cvdr.vp.wr[PORT0 + chn * PORT_STEP].pixelFmt = vpc_pipe_get_pixel_fmt(&DST_FMTCFG_(ctx, chn), PORT0);
    CHANNEL_(ctx).cvdr.vp.wr[PORT1 + chn * PORT_STEP].pixelFmt = vpc_pipe_get_pixel_fmt(&DST_FMTCFG_(ctx, chn), PORT1);
    CHANNEL_(ctx).cvdr.vp.wr[PORT2 + chn * PORT_STEP].pixelFmt = vpc_pipe_get_pixel_fmt(&DST_FMTCFG_(ctx, chn), PORT2);

    vpc_pipe_set_output_cvdr_port(ctx, top_off, left_off, width, wstride, chn, PORT0, PORT_STEP);
    if (vpc_pipe_get_pixel_fmt(&DST_FMTCFG_(ctx, chn), PORT1) != IDEL) {
        vpc_pipe_set_output_cvdr_port(ctx, top_off, left_off, width, wstride, chn, PORT1, PORT_STEP);
    }

    if (vpc_pipe_get_pixel_fmt(&DST_FMTCFG_(ctx, chn), PORT2) != IDEL) {
        vpc_pipe_set_output_cvdr_port(ctx, top_off, left_off, width, wstride, chn, PORT2, PORT_STEP);
    }

    // swap功能无法交换port0和port2的数据，需要软件交换二者地址
    if (vpc_pipe_get_fmt_rank(&DST_FMTCFG_(ctx, chn)) == BGR_PLANAR) {
        struct VP_WR tmp_wr = CHANNEL_(ctx).cvdr.vp.wr[PORT0 + chn * PORT_STEP];
        CHANNEL_(ctx).cvdr.vp.wr[PORT0 + chn * PORT_STEP] = CHANNEL_(ctx).cvdr.vp.wr[PORT2 + chn * PORT_STEP];
        CHANNEL_(ctx).cvdr.vp.wr[PORT2 + chn * PORT_STEP] = tmp_wr;
    }

    // swap功能无法交换port1和port2的数据，需要软件交换二者地址，适配yvu planner格式
    if (vpc_pipe_get_fmt_rank(&DST_FMTCFG_(ctx, chn)) == YVU_PLANAR) {
        struct VP_WR tmp_wr = CHANNEL_(ctx).cvdr.vp.wr[PORT1 + chn * PORT_STEP];
        CHANNEL_(ctx).cvdr.vp.wr[PORT1 + chn * PORT_STEP] = CHANNEL_(ctx).cvdr.vp.wr[PORT2 + chn * PORT_STEP];
        CHANNEL_(ctx).cvdr.vp.wr[PORT2 + chn * PORT_STEP] = tmp_wr;
    }
}

void nsc_pipe_set_cvdr_wr_chn(const vpc_pipe_ctx_t *ctx, uint32_t top_off, uint32_t left_off,
    const vpc_pipe_pic_info_t *dst, uint32_t chn)
{
    uint32_t width;
    const uint32_t port_step = 2;
    uint32_t wstride[COLOR_CHANNEL_NUM] = {0};
    uint8_t vpu_id = ctx->vpu_id;
    vpc_pipe_private_data_t *pdata = &ctx->pdata[vpu_id];
    (void)memcpy_s(&pdata->dst[chn], sizeof(vpc_pipe_pic_info_t), dst, sizeof(vpc_pipe_pic_info_t));
    vpc_pipe_init_format_info(&pdata->dst_fmt_info[chn], dst->picture_format);
    width = DSTPIC_(ctx, chn).picture_width;

    if (chn == 1) {
        TOP_(ctx).out1Height = dst->picture_height - 1;
        TOP_(ctx).out1Width = dst->picture_width - 1;
        TOP_(ctx).out1Format = vpc_pipe_get_vpc_format(&pdata->dst_fmt_info[chn]);
    }
    wstride[PORT0] = vpc_pipe_get_stride(&DST_FMTCFG_(ctx, chn), DSTPIC_(ctx, chn).picture_width_stride, PORT0);
    wstride[PORT1] = vpc_pipe_get_stride(&DST_FMTCFG_(ctx, chn), DSTPIC_(ctx, chn).picture_width_stride, PORT1);
    CHANNEL_(ctx).cvdr.vp.wr[PORT0 + chn * port_step].pixelFmt = vpc_pipe_get_pixel_fmt(&DST_FMTCFG_(ctx, chn), PORT0);
    CHANNEL_(ctx).cvdr.vp.wr[PORT1 + chn * port_step].pixelFmt = vpc_pipe_get_pixel_fmt(&DST_FMTCFG_(ctx, chn), PORT1);

    vpc_pipe_set_output_cvdr_port(ctx, top_off, left_off, width, wstride, chn, PORT0, port_step);
    if (vpc_pipe_get_pixel_fmt(&DST_FMTCFG_(ctx, chn), PORT1) != IDEL) {
        vpc_pipe_set_output_cvdr_port(ctx, top_off, left_off, width, wstride, chn, PORT1, port_step);
    }
}

static void nsc_pipe_set_cvdr_rd_port(const vpc_pipe_ctx_t *ctx, const vpc_pipe_pic_info_t *src,
    vpc_fmt_info_t *src_fmt_info, uint32_t port)
{
    const uint32_t port_step = 2;
    const uint32_t index = port % port_step;
    const uint32_t chn = port / port_step;
    uint32_t wstride[COLOR_CHANNEL_NUM] = {0};
    uint32_t du = vpc_pipe_get_du_val(src_fmt_info, index);
    uint32_t line_size = vpc_pipe_get_line_size(src_fmt_info, src->picture_width, index);
    uint32_t frame_height = vpc_pipe_get_frame_height(src_fmt_info, src->picture_height, index);
    uint32_t stride;
    uint64_t addr;
    uint32_t en_lelvel2_pointer = PIPELINE_(ctx).kernel.level2Pointer.srcEn;

    wstride[PORT0] = vpc_pipe_get_stride(src_fmt_info, src->picture_width_stride, PORT0);
    wstride[PORT1] = vpc_pipe_get_stride(src_fmt_info, src->picture_width_stride, PORT1);
    stride = wstride[index];
    addr = get_cvdr_base_addr_with_lelvel2_pointer(src, src_fmt_info, wstride, 0, 0, index, en_lelvel2_pointer);

    CHANNEL_(ctx).cvdr.vp.rd[port].du = du;
    CHANNEL_(ctx).cvdr.vp.rd[port].lineSize = line_size - 1;
    CHANNEL_(ctx).cvdr.vp.rd[port].frameSize = frame_height - 1;
    CHANNEL_(ctx).cvdr.vp.rd[port].stride = stride - 1;
    CHANNEL_(ctx).cvdr.vp.rd[port].addr = addr;
}

void nsc_pipe_set_cvdr_rd_chn(const vpc_pipe_ctx_t *ctx, const vpc_pipe_pic_info_t *src, uint32_t chn)
{
    const uint32_t port_step = 2;
    vpc_fmt_info_t src_fmt_info;
    vpc_pipe_init_format_info(&src_fmt_info, src->picture_format);
    if (chn == 1) {
        TOP_(ctx).in1Height = src->picture_height - 1;
        TOP_(ctx).in1Width = src->picture_width - 1;
    }

    CHANNEL_(ctx).cvdr.vp.rd[PORT0 + chn * port_step].pixelFmt = vpc_pipe_get_pixel_fmt(&src_fmt_info, PORT0);
    CHANNEL_(ctx).cvdr.vp.rd[PORT1 + chn * port_step].pixelFmt = vpc_pipe_get_pixel_fmt(&src_fmt_info, PORT1);

    nsc_pipe_set_cvdr_rd_port(ctx, src, &src_fmt_info, (PORT0 + chn * port_step));
    if (vpc_pipe_get_pixel_fmt(&src_fmt_info, PORT1) != IDEL) {
        nsc_pipe_set_cvdr_rd_port(ctx, src, &src_fmt_info, (PORT1 + chn * port_step));
    }
}

void nsc_pipe_set_pyramid_input(const vpc_pipe_ctx_t *ctx, const vpc_pipe_pic_info_t src[], uint32_t num,
    uint32_t port, uint32_t uv_sel)
{
    uint32_t i;
    uint64_t addr;
    uint32_t line_size;
    uint32_t frame_size;
    vpc_fmt_info_t src_fmt_info;
    uint32_t wstride[COLOR_CHANNEL_NUM] = {0};
    uint32_t port_id = ((uv_sel == 1) ? PORT1 : PORT0); // uv分量通过PORT1获取stride，addr等信息

    for (i = 0; i < VP_RD_NUM; i++) {
        CHANNEL_(ctx).cvdr.vp.rd[i].pixelFmt = (uint32_t)(IDEL); // reset rd port
    }

    for (i = 0; i < num; i++) {
        vpc_pipe_init_format_info(&src_fmt_info, src[i].picture_format);
        wstride[PORT0] = vpc_pipe_get_stride(&src_fmt_info, src[i].picture_width_stride, PORT0);
        wstride[PORT1] = vpc_pipe_get_stride(&src_fmt_info, src[i].picture_width_stride, PORT1);

        // pyramid的uv通道与y通道都设置成D8, line_size 不用除以2，因此line_size和pixel_fmt固定传入PORT0
        // 由于uv分量被当做D8处理，in0Height需要设置成uv的高度，不能使用y的高度
        TOP_(ctx).in0Height = vpc_pipe_get_frame_height(&src_fmt_info, src[0].picture_height, port_id) - 1;
        line_size = vpc_pipe_get_line_size(&src_fmt_info, src[i].picture_width, PORT0);
        frame_size = vpc_pipe_get_frame_height(&src_fmt_info, src[i].picture_height, port_id);
        addr = get_cvdr_base_addr(&src[i], &src_fmt_info, wstride, 0, 0, port_id);
        CHANNEL_(ctx).cvdr.vp.rd[port + i].pixelFmt = vpc_pipe_get_pixel_fmt(&src_fmt_info, PORT0);
        CHANNEL_(ctx).cvdr.vp.rd[port + i].frameSize = frame_size - 1;
        CHANNEL_(ctx).cvdr.vp.rd[port + i].lineSize = line_size - 1;
        CHANNEL_(ctx).cvdr.vp.rd[port + i].stride = wstride[port_id] - 1;
        CHANNEL_(ctx).cvdr.vp.rd[port + i].addr = addr;
        CHANNEL_(ctx).cvdr.vp.rd[port + i].du = DEFAULT_VP_RD_DU;
    }
}

void nsc_pipe_set_pyramid_output(const vpc_pipe_ctx_t *ctx, const vpc_pipe_pic_info_t dst[], uint32_t num,
    uint32_t port, uint32_t uv_sel)
{
    uint32_t i;
    uint64_t addr;
    uint32_t line_size;
    vpc_fmt_info_t dst_fmt_info;
    uint32_t wstride[COLOR_CHANNEL_NUM] = {0};
    uint32_t port_id = ((uv_sel == 1) ? PORT1 : PORT0); // uv分量通过PORT1获取stride，addr等信息

    for (i = 0; i < VP_WR_NUM; i++) {
        CHANNEL_(ctx).cvdr.vp.wr[i].pixelFmt = (uint32_t)(IDEL); // reset wr port
    }
    for (i = 0; i < num; i++) {
        vpc_pipe_init_format_info(&dst_fmt_info, dst[i].picture_format);
        wstride[PORT0] = vpc_pipe_get_stride(&dst_fmt_info, dst[i].picture_width_stride, PORT0);
        wstride[PORT1] = vpc_pipe_get_stride(&dst_fmt_info, dst[i].picture_width_stride, PORT1);

        // pyramid的uv通道与y通道都设置成D8, line_size 不用除以2，因此line_size和pixel_fmt固定传入PORT0
        line_size = vpc_pipe_get_line_size(&dst_fmt_info, dst[i].picture_width, PORT0);
        addr = get_cvdr_base_addr(&dst[i], &dst_fmt_info, wstride, 0, 0, port_id);
        CHANNEL_(ctx).cvdr.vp.wr[port + i].pixelFmt = vpc_pipe_get_pixel_fmt(&dst_fmt_info, PORT0);
        CHANNEL_(ctx).cvdr.vp.wr[port + i].lineSize = line_size - 1;
        CHANNEL_(ctx).cvdr.vp.wr[port + i].stride = wstride[port_id] - 1;
        CHANNEL_(ctx).cvdr.vp.wr[port + i].addr = addr;
    }
}

void vpc_pipe_set_out_cvdr_channel(const vpc_pipe_ctx_t *ctx, uint32_t chn)
{
    vpc_pipe_set_paste(ctx, 0, 0, DSTPIC_(ctx, chn).picture_width, chn);
}

static void vpc_pipe_set_output_cvdr_port_by_apart_info(const vpc_pipe_ctx_t *ctx, uint32_t chn, uint32_t port)
{
    uint32_t port_idx = port + chn * PORT_STEP;
    uint32_t line_size = vpc_pipe_get_line_size(&DST_FMTCFG_(ctx, chn), DST_APARTPIC_(ctx, chn).width, port);
    uint64_t addr = DST_APARTPIC_(ctx, chn).addr[port]; // 当前不支持paste
    uint32_t stride = DST_APARTPIC_(ctx, chn).stride[port];

    CHANNEL_(ctx).cvdr.vp.wr[port_idx].lineSize = line_size - 1;
    CHANNEL_(ctx).cvdr.vp.wr[port_idx].stride = stride - 1;
    CHANNEL_(ctx).cvdr.vp.wr[port_idx].addr = addr;
}

void vpc_pipe_set_out_cvdr_channel_by_apart_info(const vpc_pipe_ctx_t *ctx, uint32_t chn)
{
    CHANNEL_(ctx).cvdr.vp.wr[PORT0 + chn * PORT_STEP].pixelFmt = vpc_pipe_get_pixel_fmt(&DST_FMTCFG_(ctx, chn), PORT0);
    CHANNEL_(ctx).cvdr.vp.wr[PORT1 + chn * PORT_STEP].pixelFmt = vpc_pipe_get_pixel_fmt(&DST_FMTCFG_(ctx, chn), PORT1);
    CHANNEL_(ctx).cvdr.vp.wr[PORT2 + chn * PORT_STEP].pixelFmt = vpc_pipe_get_pixel_fmt(&DST_FMTCFG_(ctx, chn), PORT2);

    vpc_pipe_set_output_cvdr_port_by_apart_info(ctx, chn, PORT0);
    if (vpc_pipe_get_pixel_fmt(&DST_FMTCFG_(ctx, chn), PORT1) != IDEL) {
        vpc_pipe_set_output_cvdr_port_by_apart_info(ctx, chn, PORT1);
    }

    if (vpc_pipe_get_pixel_fmt(&DST_FMTCFG_(ctx, chn), PORT2) != IDEL) {
        vpc_pipe_set_output_cvdr_port_by_apart_info(ctx, chn, PORT2);
    }
}

void vpc_pipe_set_cvdr_rd_nr(const vpc_pipe_ctx_t *ctx, uint8_t port, uint8_t du)
{
    CHANNEL_(ctx).cvdr.nr.rd[port].allocatedDu = du;
}

static void vpc_pipe_in0_cvdr_copy_1port_to_3port(
    const vpc_pipe_ctx_t *ctx, uint32_t wstride[COLOR_CHANNEL_NUM], uint32_t port)
{
    uint32_t du = vpc_pipe_get_du_val(&SRC_FMTCFG_(ctx), PORT0);
    uint32_t line_size = vpc_pipe_get_line_size(&SRC_FMTCFG_(ctx), SRCROI_(ctx).width, PORT0);
    uint32_t frame_height = vpc_pipe_get_frame_height(&SRC_FMTCFG_(ctx), SRCROI_(ctx).height, PORT0);
    uint64_t addr = get_cvdr_base_addr(
        &SRCPIC_(ctx), &SRC_FMTCFG_(ctx), wstride, SRCROI_(ctx).vmin, SRCROI_(ctx).hmin, PORT0);
    uint32_t stride = vpc_pipe_get_stride(&SRC_FMTCFG_(ctx), SRCPIC_(ctx).picture_width_stride, PORT0);

    CHANNEL_(ctx).cvdr.vp.rd[port].du = du;
    CHANNEL_(ctx).cvdr.vp.rd[port].lineSize = line_size - 1;
    CHANNEL_(ctx).cvdr.vp.rd[port].frameSize = frame_height - 1;
    CHANNEL_(ctx).cvdr.vp.rd[port].stride = stride - 1;
    CHANNEL_(ctx).cvdr.vp.rd[port].addr = addr;
}

void vpc_pipe_in0_cvdr_copy_1chn_to_3chn(const vpc_pipe_ctx_t *ctx)
{
    uint32_t i;
    uint32_t wstride[COLOR_CHANNEL_NUM] = {0};

    wstride[PORT0] = vpc_pipe_get_stride(&SRC_FMTCFG_(ctx), SRCPIC_(ctx).picture_width_stride, PORT0);
    wstride[PORT1] = wstride[PORT0];
    wstride[PORT2] = wstride[PORT0];

    CHANNEL_(ctx).cvdr.vp.rd[PORT0].pixelFmt = vpc_pipe_get_pixel_fmt(&SRC_FMTCFG_(ctx), PORT0);
    CHANNEL_(ctx).cvdr.vp.rd[PORT1].pixelFmt = vpc_pipe_get_pixel_fmt(&SRC_FMTCFG_(ctx), PORT1);
    CHANNEL_(ctx).cvdr.vp.rd[PORT2].pixelFmt = vpc_pipe_get_pixel_fmt(&SRC_FMTCFG_(ctx), PORT2);

    for (i = 0; i < COLOR_CHANNEL_NUM; i++) {
        if (CHANNEL_(ctx).cvdr.vp.rd[i].pixelFmt != IDEL) {
            vpc_pipe_in0_cvdr_copy_1port_to_3port(ctx, wstride, i);
        }
    }
}

void vpc_pipe_set_input_cvdr_port_for_single_chn_by_pic(
    const vpc_pipe_ctx_t *ctx, const vpc_pipe_pic_info_t *pic, uint32_t port)
{
    vpc_fmt_info_t fmt_info;
    vpc_pipe_init_format_info(&fmt_info, pic->picture_format);

    CHANNEL_(ctx).cvdr.vp.rd[port].pixelFmt = vpc_pipe_get_pixel_fmt(&fmt_info, PORT0);
    CHANNEL_(ctx).cvdr.vp.rd[port].du = vpc_pipe_get_du_val(&fmt_info, PORT0);
    CHANNEL_(ctx).cvdr.vp.rd[port].lineSize = vpc_pipe_get_line_size(&fmt_info, pic->picture_width, PORT0) - 1;
    CHANNEL_(ctx).cvdr.vp.rd[port].frameSize = vpc_pipe_get_frame_height(&fmt_info, pic->picture_height, PORT0) - 1;
    CHANNEL_(ctx).cvdr.vp.rd[port].stride = vpc_pipe_get_stride(&fmt_info, pic->picture_width_stride, PORT0) - 1;
    CHANNEL_(ctx).cvdr.vp.rd[port].addr = (uint64_t)(pic->picture_address);
}

void vpc_pipe_set_output_cvdr_idle(const vpc_pipe_ctx_t *ctx)
{
    CHANNEL_(ctx).cvdr.vp.wr[PORT0].pixelFmt = IDEL;
    CHANNEL_(ctx).cvdr.vp.wr[PORT1].pixelFmt = IDEL;
    CHANNEL_(ctx).cvdr.vp.wr[PORT2].pixelFmt = IDEL;
}

void vpc_pipe_set_rdma_channel(const vpc_pipe_ctx_t *ctx)
{
    TOP_(ctx).rdChannelSel = RDMA_CHANNEL;
    CHANNEL_(ctx).rdma.srcyhAddrL = GET_LOW_ADDR(SRCHFBC_(ctx).luma_head_addr);
    CHANNEL_(ctx).rdma.srcyhAddrH = GET_HIGH_ADDR(SRCHFBC_(ctx).luma_head_addr);
    CHANNEL_(ctx).rdma.srcchAddrL = GET_LOW_ADDR(SRCHFBC_(ctx).chroma_head_addr);
    CHANNEL_(ctx).rdma.srcchAddrH = GET_HIGH_ADDR(SRCHFBC_(ctx).chroma_head_addr);
    CHANNEL_(ctx).rdma.srcyhStride = SRCHFBC_(ctx).luma_head_stride;
    CHANNEL_(ctx).rdma.srcchStride = SRCHFBC_(ctx).chroma_head_stride;
    CHANNEL_(ctx).rdma.srcyAddrL = GET_LOW_ADDR(SRCHFBC_(ctx).luma_payload_addr);
    CHANNEL_(ctx).rdma.srcyAddrH = GET_HIGH_ADDR(SRCHFBC_(ctx).luma_payload_addr);
    CHANNEL_(ctx).rdma.srccAddrL = GET_LOW_ADDR(SRCHFBC_(ctx).chroma_payload_addr);
    CHANNEL_(ctx).rdma.srccAddrH = GET_HIGH_ADDR(SRCHFBC_(ctx).chroma_payload_addr);
    CHANNEL_(ctx).rdma.srcyStride = SRCHFBC_(ctx).luma_payload_stride;
    CHANNEL_(ctx).rdma.srccStride = SRCHFBC_(ctx).chroma_payload_stride;
}


// 当前RAW12输入只支持YYUV，可以定制化处理
static void vpc_pipe_set_raw_rd_by_port(const vpc_pipe_ctx_t *ctx, uint8_t port)
{
    CHANNEL_(ctx).cvdr.vp.rd[port].pixelFmt = D24;
    CHANNEL_(ctx).cvdr.vp.rd[port].du = 11;  // du设置11
    CHANNEL_(ctx).cvdr.vp.rd[port].lineSize =
        SRCPIC_(ctx).picture_width / 2 - 1;  // YYUV格式lineSize为valid_width除以2 -1
    CHANNEL_(ctx).cvdr.vp.rd[port].frameSize = SRCPIC_(ctx).picture_height - 1;
    CHANNEL_(ctx).cvdr.vp.rd[port].stride = SRCPIC_(ctx).picture_width * 3 / 2 - 1;  // 步长为3/2个字节
    CHANNEL_(ctx).cvdr.vp.rd[port].addr =
        (uint64_t)(uintptr_t)(SRCPIC_(ctx).picture_address) +
        port * SRCPIC_(ctx).picture_width * SRCPIC_(ctx).picture_height * 3 / 2;  // 地址分量偏移为3/2字节单位
}

void vpc_pipe_set_raw_yyuv_rd(const vpc_pipe_ctx_t *ctx)
{
    vpc_pipe_set_raw_rd_by_port(ctx, PORT0);
    vpc_pipe_set_raw_rd_by_port(ctx, PORT1);
    vpc_pipe_set_raw_rd_by_port(ctx, PORT2);
    vpc_pipe_set_raw_rd_by_port(ctx, PORT3);
}

//当前RAW12输出支持YYUV和RGGB
static void vpc_pipe_set_raw_yyuv_wr_by_port(const vpc_pipe_ctx_t *ctx, uint8_t port,
    uint32_t valid_width, uint32_t top_offset, uint32_t left_offset)
{
    uint64_t start_addr = (uint64_t)(uintptr_t)(DSTPIC_(ctx, MAIN_CHN).picture_address);
    uint64_t picture_width = DSTPIC_(ctx, MAIN_CHN).picture_width;
    uint64_t picture_height = DSTPIC_(ctx, MAIN_CHN).picture_height;
    
    CHANNEL_(ctx).cvdr.vp.wr[port].pixelFmt = D24;
    CHANNEL_(ctx).cvdr.vp.wr[port].lineSize = valid_width / 2 - 1; // YYUV格式lineSize为valid_width除以2 -1
    CHANNEL_(ctx).cvdr.vp.wr[port].stride = (uint32_t)(picture_width * 3 / 2 - 1); // 步长偏移为3/2字节
    CHANNEL_(ctx).cvdr.vp.wr[port].addr = start_addr + // 起始地址
                                          port * picture_width * picture_height * 3 / 2 + // 分量偏移为3/2字节
                                          top_offset * picture_width * 3 / 2 + // 行偏移为3/2字节
                                          left_offset * 3 / 2; // 列偏移为3/2字节
}
// for YYUV
void vpc_pipe_set_raw_yyuv_wr(
    const vpc_pipe_ctx_t *ctx, uint32_t valid_width, uint32_t top_offset, uint32_t left_offset)
{
    vpc_pipe_set_raw_yyuv_wr_by_port(ctx, PORT0, valid_width, top_offset, left_offset);
    vpc_pipe_set_raw_yyuv_wr_by_port(ctx, PORT1, valid_width, top_offset, left_offset);
    vpc_pipe_set_raw_yyuv_wr_by_port(ctx, PORT2, valid_width, top_offset, left_offset);
    vpc_pipe_set_raw_yyuv_wr_by_port(ctx, PORT3, valid_width, top_offset, left_offset);
}

// for bayer
void vpc_pipe_set_raw_bayer_wr(const vpc_pipe_ctx_t *ctx)
{
    CHANNEL_(ctx).cvdr.vp.wr[PORT0].pixelFmt = D24;
    CHANNEL_(ctx).cvdr.vp.wr[PORT0].lineSize = DSTPIC_(ctx, MAIN_CHN).picture_width - 1;  // picture_width-1配置
    CHANNEL_(ctx).cvdr.vp.wr[PORT0].stride =
        DSTPIC_(ctx, MAIN_CHN).picture_width * 3 * 2 - 1;  // 步长等于width * 3 * 2 - 1
    CHANNEL_(ctx).cvdr.vp.wr[PORT0].addr = (uint64_t)(uintptr_t)(DSTPIC_(ctx, MAIN_CHN).picture_address);

    CHANNEL_(ctx).cvdr.vp.wr[PORT1].pixelFmt = D24;
    CHANNEL_(ctx).cvdr.vp.wr[PORT1].lineSize = DSTPIC_(ctx, MAIN_CHN).picture_width - 1;  // picture_width-1配置
    CHANNEL_(ctx).cvdr.vp.wr[PORT1].stride =
        DSTPIC_(ctx, MAIN_CHN).picture_width * 3 * 2 - 1;  // 步长等于width * 3 * 2 - 1
    CHANNEL_(ctx).cvdr.vp.wr[PORT1].addr = (uint64_t)(uintptr_t)(DSTPIC_(ctx, MAIN_CHN).picture_address) +
                                           DSTPIC_(ctx, MAIN_CHN).picture_width * 3;  // 3行偏移系数，RGGB排布
}